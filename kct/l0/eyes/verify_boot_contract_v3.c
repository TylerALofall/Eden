/*
 * tools/verify_boot_contract.c (v3 - GRUB 2.12 & check-6 fixes, 2026-11-19)
 *
 * Host-executable C99 verifier for the ELF64 & Multiboot2 v2.0 boot contract.
 * 7-bit clean ASCII (A-29). Zero heap, zero external dependencies.
 *
 * Checks on the compiled binary:
 * 1. ELF64 little-endian x86-64 static executable (ET_EXEC, EM_X86_64) with
 *    a valid in-bounds section header table (e_shnum >= 1, e_shoff != 0,
 *    e_shentsize >= 64), matching GRUB 2.12 kern/elfXX.c requirements.
 * 2. Every PT_LOAD segment: p_vaddr == p_paddr, p_paddr >= 0x00100000 (1 MiB),
 *    4 KiB aligned, p_offset + p_filesz <= flen, p_memsz >= p_filesz, no
 *    64-bit wraparound on p_paddr + p_memsz.
 * 3. No two PT_LOAD segments overlap in physical address space
 *    [p_paddr, p_paddr + p_memsz).
 * 4. For minimal 1-section (null-header-only) ELF images (e_shnum == 1, such
 *    as kct_front/hex2 outputs), the executable PT_LOAD segment must cover
 *    the entire file (p_offset + p_filesz == flen) so no trailing code or
 *    data is cut off.
 * 5. Multiboot2 header is located within the first 32768 bytes of the file,
 *    is 8-byte aligned, has magic == 0xE85250D6, arch == 0, header_length >= 24
 *    (multiple of 8), 32-bit unsigned sum (magic + arch + len + cksum) == 0,
 *    and terminating end tag (type=0, flags=0, size=8) at mb2_off + mb2_len - 8.
 * 6. ELF entry point `e_entry` lies inside an executable (PF_X) PT_LOAD
 *    segment and strictly at or after the Multiboot2 header's end address
 *    when the header lies in that same segment.
 */

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define MAX_ELF_BYTES    (1024U * 1024U) /* 1 MiB fixed buffer */
#define MAX_LOAD_SEGS    16U
#define MB2_SEARCH_LIMIT 32768U
#define MB2_MAGIC        0xE85250D6U

struct load_seg {
    uint64_t p_offset;
    uint64_t p_paddr;
    uint64_t p_filesz;
    uint64_t p_memsz;
    uint64_t p_end_excl;
    uint32_t p_flags;
};

static uint8_t g_elf[MAX_ELF_BYTES];

static uint16_t r16(const uint8_t *p)
{
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8U);
}

static uint32_t r32(const uint8_t *p)
{
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8U) |
           ((uint32_t)p[2] << 16U) |
           ((uint32_t)p[3] << 24U);
}

static uint64_t r64(const uint8_t *p)
{
    return (uint64_t)r32(p) | ((uint64_t)r32(p + 4) << 32U);
}

int main(int argc, char **argv)
{
    const char *path = (argc > 1) ? argv[1] : "build/shakti_kernel.elf";
    FILE *fp;
    size_t flen;
    uint16_t e_type, e_machine, e_phnum, e_phentsize, e_shentsize, e_shnum;
    uint64_t e_entry, e_phoff, e_shoff, sh_total;
    uint16_t i;
    size_t load_cnt = 0U;
    size_t a, b;
    struct load_seg loads[MAX_LOAD_SEGS];
    int found_exec_load = 0;
    size_t exec_idx = 0U;
    size_t mb2_off = 0U;
    int found_mb2 = 0;
    uint32_t mb2_arch = 0U, mb2_len = 0U, mb2_cksum = 0U, mb2_sum = 0U;
    uint16_t end_type = 0U, end_flags = 0U;
    uint32_t end_size = 0U;

    fp = fopen(path, "rb");
    if (fp == NULL) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (cannot open %s)\n", path);
        return 1;
    }
    flen = fread(g_elf, 1U, sizeof(g_elf), fp);
    if (!feof(fp) || ferror(fp) || flen < 64U) {
        (void)fclose(fp);
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (invalid or >1MiB ELF size %lu)\n",
                (unsigned long)flen);
        return 1;
    }
    (void)fclose(fp);

    /* 1. ELF64 header & GRUB 2.12 section header table checks */
    if (g_elf[0] != 0x7FU || g_elf[1] != 'E' || g_elf[2] != 'L' || g_elf[3] != 'F' ||
        g_elf[4] != 2U /* ELFCLASS64 */ || g_elf[5] != 1U /* ELFDATA2LSB */) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (not ELF64 LSB)\n");
        return 1;
    }

    e_type      = r16(g_elf + 16);
    e_machine   = r16(g_elf + 18);
    e_entry     = r64(g_elf + 24);
    e_phoff     = r64(g_elf + 32);
    e_shoff     = r64(g_elf + 40);
    e_phentsize = r16(g_elf + 54);
    e_phnum     = r16(g_elf + 56);
    e_shentsize = r16(g_elf + 58);
    e_shnum     = r16(g_elf + 60);

    if (e_type != 2U /* ET_EXEC */ || e_machine != 62U /* EM_X86_64 */) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (e_type=%u e_machine=%u)\n", e_type, e_machine);
        return 1;
    }
    if (e_phentsize < 56U || e_phoff + (uint64_t)e_phnum * e_phentsize > flen) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (program headers out of bounds)\n");
        return 1;
    }
    sh_total = (uint64_t)e_shnum * (uint64_t)e_shentsize;
    if (e_shnum == 0U || e_shoff == 0ULL || e_shentsize < 64U ||
        e_shoff + sh_total < e_shoff || e_shoff + sh_total > flen) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (GRUB 2.12 requires valid section table: e_shoff=%llu e_shentsize=%u e_shnum=%u)\n",
                (unsigned long long)e_shoff, e_shentsize, e_shnum);
        return 1;
    }

    /* 2. Validate every PT_LOAD segment */
    for (i = 0U; i < e_phnum; i++) {
        const uint8_t *ph = g_elf + e_phoff + (size_t)i * e_phentsize;
        uint32_t p_type   = r32(ph + 0);
        uint32_t p_flags  = r32(ph + 4);
        uint64_t p_offset = r64(ph + 8);
        uint64_t p_vaddr  = r64(ph + 16);
        uint64_t p_paddr  = r64(ph + 24);
        uint64_t p_filesz = r64(ph + 32);
        uint64_t p_memsz  = r64(ph + 40);

        if (p_type == 1U /* PT_LOAD */) {
            uint64_t end_excl;
            if (load_cnt >= MAX_LOAD_SEGS) {
                fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (too many PT_LOAD segments)\n");
                return 1;
            }
            if (p_vaddr != p_paddr) {
                fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (PT_LOAD[%u] vaddr != paddr)\n", i);
                return 1;
            }
            if (p_paddr < 0x00100000ULL || (p_paddr & 0xFFFULL) != 0ULL) {
                fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (PT_LOAD[%u] paddr=0x%llX not >=1MiB 4K-aligned)\n",
                        i, (unsigned long long)p_paddr);
                return 1;
            }
            if (p_offset + p_filesz < p_offset || p_offset + p_filesz > flen || p_memsz < p_filesz) {
                fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (PT_LOAD[%u] invalid file/mem size)\n", i);
                return 1;
            }
            end_excl = p_paddr + p_memsz;
            if (end_excl < p_paddr) {
                fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (PT_LOAD[%u] paddr+memsz wraparound)\n", i);
                return 1;
            }
            loads[load_cnt].p_offset   = p_offset;
            loads[load_cnt].p_paddr    = p_paddr;
            loads[load_cnt].p_filesz   = p_filesz;
            loads[load_cnt].p_memsz    = p_memsz;
            loads[load_cnt].p_end_excl = end_excl;
            loads[load_cnt].p_flags    = p_flags;

            if ((p_flags & 1U) != 0U /* PF_X */ &&
                p_filesz > 0ULL &&
                e_entry >= p_paddr && e_entry < p_paddr + p_filesz) {
                found_exec_load = 1;
                exec_idx = load_cnt;
            }
            load_cnt++;
        }
    }

    if (!found_exec_load) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (e_entry=0x%llX not inside executable PT_LOAD)\n",
                (unsigned long long)e_entry);
        return 1;
    }

    /* 3. Ensure no two PT_LOAD segments overlap in physical memory */
    for (a = 0U; a < load_cnt; a++) {
        for (b = a + 1U; b < load_cnt; b++) {
            if (loads[a].p_paddr < loads[b].p_end_excl &&
                loads[b].p_paddr < loads[a].p_end_excl) {
                fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (PT_LOAD overlap between [%lu] and [%lu])\n",
                        (unsigned long)a, (unsigned long)b);
                return 1;
            }
        }
    }

    /* 4. For minimal 1-section (null-header) ELFs (e_shnum == 1), require full file coverage */
    if (e_shnum == 1U && (loads[exec_idx].p_offset + loads[exec_idx].p_filesz) != (uint64_t)flen) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (minimal ELF exec PT_LOAD filesz=%llu != flen=%lu)\n",
                (unsigned long long)loads[exec_idx].p_filesz, (unsigned long)flen);
        return 1;
    }

    /* 5. Search first 32 KiB for 8-byte aligned Multiboot2 header */
    for (mb2_off = 0U; mb2_off + 24U <= flen && mb2_off + 24U <= MB2_SEARCH_LIMIT; mb2_off += 8U) {
        if (r32(g_elf + mb2_off) == MB2_MAGIC) {
            found_mb2 = 1;
            break;
        }
    }

    if (!found_mb2) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (Multiboot2 magic 0xE85250D6 not found in first 32 KiB)\n");
        return 1;
    }

    mb2_arch  = r32(g_elf + mb2_off + 4U);
    mb2_len   = r32(g_elf + mb2_off + 8U);
    mb2_cksum = r32(g_elf + mb2_off + 12U);
    mb2_sum   = MB2_MAGIC + mb2_arch + mb2_len + mb2_cksum;

    if (mb2_arch != 0U) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (mb2_arch=%u != 0)\n", mb2_arch);
        return 1;
    }
    if (mb2_len < 24U || (mb2_len & 7U) != 0U || mb2_off + mb2_len > flen) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (invalid mb2_len=%u)\n", mb2_len);
        return 1;
    }
    if (mb2_sum != 0U) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (mb2 checksum sum=0x%08X != 0)\n", mb2_sum);
        return 1;
    }

    /* Terminating end tag (type=0, flags=0, size=8) */
    end_type  = r16(g_elf + mb2_off + mb2_len - 8U);
    end_flags = r16(g_elf + mb2_off + mb2_len - 6U);
    end_size  = r32(g_elf + mb2_off + mb2_len - 4U);

    if (end_type != 0U || end_flags != 0U || end_size != 8U) {
        fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (invalid end tag type=%u flags=%u size=%u)\n",
                end_type, end_flags, end_size);
        return 1;
    }

    /* 6. If Multiboot2 header lies inside exec PT_LOAD, e_entry must be >= mb2_paddr_end */
    if (mb2_off >= loads[exec_idx].p_offset &&
        mb2_off + mb2_len <= loads[exec_idx].p_offset + loads[exec_idx].p_filesz) {
        uint64_t mb2_paddr_start = loads[exec_idx].p_paddr + (mb2_off - loads[exec_idx].p_offset);
        uint64_t mb2_paddr_end   = mb2_paddr_start + mb2_len;
        if (e_entry < mb2_paddr_end) {
            fprintf(stderr, "VERIFY_BOOT_CONTRACT: FAIL (e_entry=0x%llX precedes Multiboot2 header end 0x%llX)\n",
                    (unsigned long long)e_entry, (unsigned long long)mb2_paddr_end);
            return 1;
        }
    }

    printf("VERIFY_BOOT_CONTRACT: PASS (file=%s loads=%lu shnum=%u e_entry=0x%llX mb2_off=0x%lX mb2_len=%u cksum=0x%08X sum=0x%08X end_tag=0:0:8)\n",
           path,
           (unsigned long)load_cnt,
           e_shnum,
           (unsigned long long)e_entry,
           (unsigned long)mb2_off,
           mb2_len,
           mb2_cksum,
           mb2_sum);
    return 0;
}