/* kct_mkshakti_gate3.c - Pure KCT C99 Multiboot2 ELF64 builder for Shakti Gate 3.
 *
 * Usage: kct_mkshakti_gate3 <abs kmain.elf> <abs out.elf> <mode: 0=clean, 1=tamper, 2=dark_fault>
 * Zero gcc, zero as, zero ld, zero heap, zero float, 100% frozen KCT chain.
 */
struct kct_obj {
    char *base;
    long cap;
};

long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"

char in_path[4096];
char out_path[4096];
char mode_str[16];
char kbuf[65536];
char out[262144];
long klen;
long cp;

void p8(long at, long v) { out[at] = v & 255; }
void p16(long at, long v) { p8(at, v); p8(at + 1, v >> 8); }
void p32(long at, long v) { p16(at, v); p16(at + 2, v >> 16); }
void p64(long at, long v) { p32(at, v); p32(at + 4, v >> 32); }

void e1(long a) { p8(cp, a); cp++; }
void e2(long a, long b) { e1(a); e1(b); }
void e3(long a, long b, long c) { e1(a); e1(b); e1(c); }
void e4(long a, long b, long c, long d) { e1(a); e1(b); e1(c); e1(d); }
void e16(long v) { p16(cp, v); cp += 2; }
void e32(long v) { p32(cp, v); cp += 4; }
void e64(long lo, long hi) { p32(cp, lo); p32(cp + 4, hi); cp += 8; }
void ecall(long target, long off_code) { e1(0xE8); e32(target - (0x100000 + (cp - off_code) + 4)); }

long emit_str(long at, char *s)
{
    long i;
    i = 0;
    while (s[i]) { p8(at, s[i]); at++; i++; }
    p8(at, 0);
    return at + 1;
}

long read_all(char *p, char *buf, long cap)
{
    long fd;
    long tot;
    long g;
    fd = sys_open(p, 0, 0);
    if (fd < 0) return -1;
    tot = 0;
    while (tot < cap) {
        g = sys_read(fd, buf + tot, cap - tot);
        if (g < 0) { sys_close(fd); return -1; }
        if (g == 0) break;
        tot += g;
    }
    sys_close(fd);
    return tot;
}

long write_all(char *p, char *buf, long n)
{
    long fd;
    long off;
    long w;
    fd = sys_open(p, 577, 420);
    if (fd < 0) return -1;
    off = 0;
    while (off < n) {
        w = sys_write(fd, buf + off, n - off);
        if (w <= 0) { sys_close(fd); return -1; }
        off += w;
    }
    if (sys_close(fd) < 0) return -1;
    return 0;
}

long main(void)
{
    struct kct_obj a1;
    struct kct_obj a2;
    struct kct_obj a3;
    long mode;
    long i;
    long fn_main_addr;
    long rel;
    long p;
    long jz_pos;
    long str_lock;
    long str_ready;
    long str_fault;
    long str_pf;
    long putc_fn;
    long puts_fn;
    long shstr_off;
    long shoff;
    long total_sz;
    long off_code;
    long off_light;
    long off_dark;

    if (kct_argc() != 4) return 2;
    a1.base = in_path; a1.cap = 4096;
    a2.base = out_path; a2.cap = 4096;
    a3.base = mode_str; a3.cap = 16;
    if (kct_arg(1, &a1) <= 0 || in_path[0] != 47) return 2;
    if (kct_arg(2, &a2) <= 0 || out_path[0] != 47) return 2;
    if (kct_arg(3, &a3) <= 0) return 2;
    mode = mode_str[0] - 48;
    if (mode < 0 || mode > 2) return 2;

    klen = read_all(in_path, kbuf, 65536);
    if (klen < 256) return 1;

    rel = (kbuf[177] & 255) | ((kbuf[178] & 255) << 8) | ((kbuf[179] & 255) << 16) | ((kbuf[180] & 255) << 24);
    rel = (rel << 32) >> 32;
    fn_main_addr = 0x4000b5 + rel;

    off_code = 4096;
    off_light = 8192;
    off_dark = 12288;
    shstr_off = 512;
    shoff = 16384;
    total_sz = shoff + 4 * 64;

    i = 0;
    while (i < total_sz) { out[i] = 0; i++; }

    i = 0;
    while (i < klen) {
        p8(off_light + i, kbuf[i] & 255);
        p8(off_dark + i, (255 - (kbuf[i] & 255)) & 255);
        i++;
    }
    if (mode == 1) {
        p8(off_light + klen - 16, (out[off_light + klen - 16] ^ 8) & 255);
    }

    /* ELF64 Header */
    p8(0, 127); p8(1, 69); p8(2, 76); p8(3, 70);
    p8(4, 2); p8(5, 1); p8(6, 1); p8(7, 0);
    p16(16, 2); p16(18, 62); p32(20, 1);
    p64(24, 0x100020);
    p64(32, 64);
    p64(40, shoff);
    p16(52, 64); p16(54, 56); p16(56, 3);
    p16(58, 64); p16(60, 4);  p16(62, 3);

    /* PT_LOAD[0]: trampoline 0x100000 */
    p32(64 + 0, 1); p32(64 + 4, 7);
    p64(64 + 8, off_code); p64(64 + 16, 0x100000); p64(64 + 24, 0x100000);
    p64(64 + 32, 4096); p64(64 + 40, 0x10000); p64(64 + 48, 4096);

    /* PT_LOAD[1]: Light 0x400000 */
    p32(120 + 0, 1); p32(120 + 4, 5);
    p64(120 + 8, off_light); p64(120 + 16, 0x400000); p64(120 + 24, 0x400000);
    p64(120 + 32, klen); p64(120 + 40, klen); p64(120 + 48, 4096);

    /* PT_LOAD[2]: Dark 0x420000 */
    p32(176 + 0, 1); p32(176 + 4, 4);
    p64(176 + 8, off_dark); p64(176 + 16, 0x420000); p64(176 + 24, 0x420000);
    p64(176 + 32, klen); p64(176 + 40, klen); p64(176 + 48, 4096);

    /* .shstrtab */
    p8(shstr_off, 0);
    emit_str(shstr_off + 1, ".text");
    emit_str(shstr_off + 7, ".shakti_night");
    emit_str(shstr_off + 21, ".shstrtab");

    /* Section headers */
    p32(shoff + 64 + 0, 1); p32(shoff + 64 + 4, 1); p64(shoff + 64 + 8, 6);
    p64(shoff + 64 + 16, 0x100000); p64(shoff + 64 + 24, off_code); p64(shoff + 64 + 32, 4096); p64(shoff + 64 + 48, 4096);

    p32(shoff + 128 + 0, 7); p32(shoff + 128 + 4, 1); p64(shoff + 128 + 8, 2);
    p64(shoff + 128 + 16, 0x420000); p64(shoff + 128 + 24, off_dark); p64(shoff + 128 + 32, klen); p64(shoff + 128 + 48, 4096);

    p32(shoff + 192 + 0, 21); p32(shoff + 192 + 4, 3); p64(shoff + 192 + 24, shstr_off); p64(shoff + 192 + 32, 32); p64(shoff + 192 + 48, 1);

    /* Multiboot2 header */
    p32(off_code + 0, 0xE85250D6);
    p32(off_code + 4, 0);
    p32(off_code + 8, 24);
    p32(off_code + 12, (0 - (0xE85250D6 + 24)) & 0xffffffff);
    p16(off_code + 16, 0); p16(off_code + 18, 0); p32(off_code + 20, 8);

    /* Strings at 0x100700 */
    p = off_code + 0x700;
    str_lock  = 0x100000 + (p - off_code); p = emit_str(p, "DARK_LOCK: CR0.WP=1 NX=1 night_start=0x00420000\n");
    str_ready = 0x100000 + (p - off_code); p = emit_str(p, "SHAKTI_HOME: status=READY halt=expected_m1\n");
    str_fault = 0x100000 + (p - off_code); p = emit_str(p, "GATE3_FAULT_TEST: writing 1 byte to 0x00420000...\n");
    str_pf    = 0x100000 + (p - off_code); p = emit_str(p, "EXC: vec=14 (#PF) cr2=0x00420000 halt=immutable_dark\n");

    /* GDT64 at 0x100800 */
    p64(off_code + 0x800, 0);
    p32(off_code + 0x808, 0x0000FFFF); p32(off_code + 0x80C, 0x00AF9B00);
    p32(off_code + 0x810, 0x0000FFFF); p32(off_code + 0x814, 0x00CF9300);
    p16(off_code + 0x818, 23);
    p32(off_code + 0x81A, 0x100800);

    /* com1_putc(al) at 0x100600 */
    putc_fn = 0x100600;
    cp = off_code + 0x600;
    e1(0x50);                               /* push rax */
    e2(0x66, 0xBA); e16(0x03FD);            /* mov dx, 0x3FD */
    e1(0xEC);                               /* in al, dx */
    e2(0xA8, 0x20);                         /* test al, 0x20 */
    e2(0x74, 0xFB);                         /* jz -5 */
    e1(0x58);                               /* pop rax */
    e2(0x66, 0xBA); e16(0x03F8);            /* mov dx, 0x3F8 */
    e1(0xEE);                               /* out dx, al */
    e1(0xC3);                               /* ret */

    /* com1_puts(rsi) at 0x100640 */
    puts_fn = 0x100640;
    cp = off_code + 0x640;
    e1(0xAC);                               /* lodsb */
    e2(0x84, 0xC0);                         /* test al, al */
    e2(0x74, 0x14);                         /* jz +20 (ret) */
    e2(0x3C, 0x0A);                         /* cmp al, 10 */
    e2(0x75, 0x09);                         /* jne +9 */
    e2(0xB0, 0x0D);                         /* mov al, 13 */
    ecall(putc_fn, off_code);
    e2(0xB0, 0x0A);                         /* mov al, 10 */
    ecall(putc_fn, off_code);
    e2(0xEB, 0xE7);                         /* jmp -25 */
    e1(0xC3);                               /* ret */

    /* #PF ISR at 0x100680 */
    cp = off_code + 0x680;
    e1(0xFA);                               /* cli */
    e2(0x48, 0xBE); e64(str_pf, 0);         /* mov rsi, str_pf */
    ecall(puts_fn, off_code);
    e3(0xF4, 0xEB, 0xFD);                   /* hlt; jmp -3 */

    /* 32-bit _start at 0x100020 */
    cp = off_code + 0x20;
    e2(0xFA, 0xFC);                         /* cli; cld */
    e1(0xBF); e32(0x104000);                /* mov edi, 0x104000 */
    e1(0xB9); e32(7168);                    /* mov ecx, 7168 */
    e2(0x31, 0xC0);                         /* xor eax, eax */
    e2(0xF3, 0xAB);                         /* rep stosd */

    e1(0xBF); e32(0x600000);                /* mov edi, 0x600000 */
    e1(0xB9); e32(16384);                   /* mov ecx, 16384 */
    e2(0xF3, 0xAB);                         /* rep stosd */

    e2(0xC7, 0x05); e32(0x104000); e32(0x105003);
    e2(0xC7, 0x05); e32(0x105000); e32(0x106003);
    e2(0xC7, 0x05); e32(0x106000); e32(0x00000083);
    e2(0xC7, 0x05); e32(0x106008); e32(0x00200083);
    e2(0xC7, 0x05); e32(0x106010); e32(0x00107003);
    e2(0xC7, 0x05); e32(0x106018); e32(0x00600083);

    e1(0xBF); e32(0x107000);                /* mov edi, 0x107000 */
    e1(0xB8); e32(0x400003);                /* mov eax, 0x400003 */
    e1(0xB9); e32(512);                     /* mov ecx, 512 */
    e2(0x89, 0x07);                         /* mov [edi], eax */
    e1(0x05); e32(4096);                    /* add eax, 4096 */
    e3(0x83, 0xC7, 0x08);                   /* add edi, 8 */
    e2(0xE2, 0xF4);                         /* loop -12 */

    e1(0xB8); e32(0x104000);                /* mov eax, 0x104000 */
    e3(0x0F, 0x22, 0xD8);                   /* mov cr3, eax */

    e3(0x0F, 0x20, 0xE0);                   /* mov eax, cr4 */
    e3(0x83, 0xC8, 0x20);                   /* or eax, 0x20 */
    e3(0x0F, 0x22, 0xE0);                   /* mov cr4, eax */

    e1(0xB9); e32(0xC0000080);              /* mov ecx, IA32_EFER */
    e2(0x0F, 0x32);                         /* rdmsr */
    e1(0x0D); e32(0x900);                   /* or eax, LME|NXE */
    e2(0x0F, 0x30);                         /* wrmsr */

    e3(0x0F, 0x20, 0xC0);                   /* mov eax, cr0 */
    e1(0x0D); e32(0x80000000);              /* or eax, PG */
    e3(0x0F, 0x22, 0xC0);                   /* mov cr0, eax */

    e3(0x0F, 0x01, 0x15); e32(0x100818);    /* lgdt [0x100818] */
    e1(0xEA); e32(0x100200); e16(0x0008);   /* jmp 0x08:0x100200 */

    /* 64-bit mode at 0x100200 */
    cp = off_code + 0x200;
    e2(0x66, 0xB8); e16(0x0010);            /* mov ax, 0x10 */
    e2(0x8E, 0xD8); e2(0x8E, 0xC0); e2(0x8E, 0xD0); /* ds, es, ss */
    e2(0x48, 0xBC); e64(0x10B000, 0);       /* mov rsp, 0x10B000 */

    /* IDT entry 14 (#PF) -> 0x100680 */
    e2(0x48, 0xBF); e64(0x1080E0, 0);
    e2(0x48, 0xB8); e64(0x00080680, 0x00108E00);
    e3(0x48, 0x89, 0x07);
    e2(0x48, 0xBF); e64(0x108200, 0);
    e3(0x66, 0xC7, 0x07); e16(255);
    e2(0x48, 0xB8); e64(0x108000, 0);
    e4(0x48, 0x89, 0x47, 0x02);
    e3(0x0F, 0x01, 0x1F);                   /* lidt [rdi] */

    /* Mailbox 0x102000 = klen */
    e2(0x48, 0xBF); e64(0x102000, 0);
    e2(0x48, 0xB8); e64(klen, 0);
    e3(0x48, 0x89, 0x07);

    /* Call fn_main inside KCT-compiled kmain.elf */
    e2(0x48, 0xB8); e64(fn_main_addr, 0);
    e2(0xFF, 0xD0);                         /* call rax */
    e1(0x50);                               /* push rax */

    /* Print COM1 output buffer at 0x103000 */
    e2(0x48, 0xBE); e64(0x103000, 0);
    ecall(puts_fn, off_code);

    /* Check status */
    e1(0x58);                               /* pop rax */
    e3(0x48, 0x85, 0xC0);                   /* test rax, rax */
    jz_pos = cp;
    e2(0x74, 0x04);                         /* jz +4 */
    e4(0xFA, 0xF4, 0xEB, 0xFD);             /* cli; hlt; jmp -3 */

    /* Lock Dark pages pt_4m[32..47] (0x420000..0x42FFFF) -> R/W=0, NX=1 */
    e2(0x48, 0xBF); e64(0x107100, 0);
    e1(0xB9); e32(16);
    e2(0x48, 0xBA); e64(0, 0x80000000);
    e3(0x48, 0x8B, 0x07);
    e2(0x24, 0xFD);
    e3(0x48, 0x09, 0xD0);
    e3(0x48, 0x89, 0x07);
    e4(0x48, 0x83, 0xC7, 0x08);
    e2(0xFF, 0xC9);
    e2(0x75, 0xED);

    /* Reload CR3 */
    e3(0x0F, 0x20, 0xD8);
    e3(0x0F, 0x22, 0xD8);

    /* Enable CR0.WP (bit 16) */
    e3(0x0F, 0x20, 0xC0);
    e2(0x48, 0x0D); e32(0x10000);
    e3(0x0F, 0x22, 0xC0);

    /* Print DARK_LOCK */
    e2(0x48, 0xBE); e64(str_lock, 0);
    ecall(puts_fn, off_code);

    if (mode == 2) {
        e2(0x48, 0xBE); e64(str_fault, 0);
        ecall(puts_fn, off_code);
        e2(0x48, 0xBF); e64(0x420000, 0);
        e3(0xC6, 0x07, 0x55);               /* mov byte ptr [rdi], 0x55 -> #PF */
    } else {
        e2(0x48, 0xBE); e64(str_ready, 0);
        ecall(puts_fn, off_code);
    }
    e3(0xF4, 0xEB, 0xFD);

    if (write_all(out_path, out, total_sz) < 0) return 1;
    return 0;
}
