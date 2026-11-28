#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include "mem_map.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define CHECK(cond, msg) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg)); \
    } \
} while (0)

static void write_u32_le(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFFU);
    p[1] = (uint8_t)((v >> 8U) & 0xFFU);
    p[2] = (uint8_t)((v >> 16U) & 0xFFU);
    p[3] = (uint8_t)((v >> 24U) & 0xFFU);
}

static void write_u64_le(uint8_t *p, uint64_t v)
{
    write_u32_le(p, (uint32_t)(v & 0xFFFFFFFFULL));
    write_u32_le(p + 4, (uint32_t)(v >> 32U));
}

static size_t build_valid_mb2_three_regions(uint8_t *buf)
{
    uint32_t off = 0U;
    uint32_t mmap_size;

    memset(buf, 0, 256U);
    off = 8U; /* Reserve MB2 header */

    /* Dummy tag: type=1 (boot cmdline), size=13 (tests 8-byte alignment rounding to 16) */
    write_u32_le(buf + off + 0U, 1U);
    write_u32_le(buf + off + 4U, 13U);
    off += 16U;

    /* Memory map tag (type=6) with 3 entries (24 bytes each) */
    mmap_size = 16U + 3U * 24U;
    write_u32_le(buf + off + 0U, SHAKTI_MB2_TAG_MMAP);
    write_u32_le(buf + off + 4U, mmap_size);
    write_u32_le(buf + off + 8U, 24U); /* entry_size */
    write_u32_le(buf + off + 12U, 0U); /* entry_version */
    off += 16U;

    /* Entry 0: Low RAM 0x00000000 .. 0x0009FC00 (Available = 1) */
    write_u64_le(buf + off + 0U, 0x00000000ULL);
    write_u64_le(buf + off + 8U, 0x0009FC00ULL);
    write_u32_le(buf + off + 16U, SHAKTI_MMAP_TYPE_AVAILABLE);
    write_u32_le(buf + off + 20U, 0U);
    off += 24U;

    /* Entry 1: BIOS/VGA Reserved 0x0009FC00 .. 0x00100000 (Reserved = 2) */
    write_u64_le(buf + off + 0U, 0x0009FC00ULL);
    write_u64_le(buf + off + 8U, 0x00060400ULL);
    write_u32_le(buf + off + 16U, SHAKTI_MMAP_TYPE_RESERVED);
    write_u32_le(buf + off + 20U, 0U);
    off += 24U;

    /* Entry 2: High RAM 0x00100000 .. 0x40000000 (1 GiB - 1 MiB, Available = 1) */
    write_u64_le(buf + off + 0U, 0x00100000ULL);
    write_u64_le(buf + off + 8U, 0x3FF00000ULL);
    write_u32_le(buf + off + 16U, SHAKTI_MMAP_TYPE_AVAILABLE);
    write_u32_le(buf + off + 20U, 0U);
    off += 24U;

    /* End tag: type=0, size=8 */
    write_u32_le(buf + off + 0U, SHAKTI_MB2_TAG_END);
    write_u32_le(buf + off + 4U, 8U);
    off += 8U;

    /* Write total_size at offset 0 */
    write_u32_le(buf + 0U, off);
    return (size_t)off;
}

static void test_valid_parse_and_range_check(void)
{
    uint64_t aligned_backing[64];
    uint8_t *buf = (uint8_t *)aligned_backing;
    struct shakti_mem_map map;
    int rc;

    (void)build_valid_mb2_three_regions(buf);
    rc = shakti_mem_map_parse_mb2(buf, &map);
    CHECK(rc == SHAKTI_MMAP_OK, "valid 3-region MB2 map parses OK");
    CHECK(map.count == 3U, "3 regions recorded");
    CHECK(map.total_available_bytes == (0x0009FC00ULL + 0x3FF00000ULL), "total available bytes match");
    CHECK(map.total_reserved_bytes == 0x00060400ULL, "total reserved bytes match");

    /* Kernel range [0x00100000, 0x0010B000) is inside Entry 2 (Available) */
    CHECK(shakti_mem_map_range_is_available(&map, 0x00100000ULL, 0x0010B000ULL) == 1,
          "kernel physical range in available RAM");

    /* Range crossing reserved boundary [0x000F0000, 0x00101000) must be rejected */
    CHECK(shakti_mem_map_range_is_available(&map, 0x000F0000ULL, 0x00101000ULL) == 0,
          "range crossing reserved BIOS hole rejected");

    /* Range inside reserved region [0x000A0000, 0x000B0000) must be rejected */
    CHECK(shakti_mem_map_range_is_available(&map, 0x000A0000ULL, 0x000B0000ULL) == 0,
          "range inside reserved BIOS region rejected");

    /* Inverted or zero-size range rejected */
    CHECK(shakti_mem_map_range_is_available(&map, 0x00100000ULL, 0x00100000ULL) == 0,
          "zero-length range query rejected");
}

static void test_null_alignment_and_size_guards(void)
{
    uint64_t aligned_backing[64];
    uint8_t *buf = (uint8_t *)aligned_backing;
    struct shakti_mem_map map;

    (void)build_valid_mb2_three_regions(buf);

    CHECK(shakti_mem_map_parse_mb2(NULL, &map) == SHAKTI_MMAP_ERR_NULL, "NULL buf rejected");
    CHECK(shakti_mem_map_parse_mb2(buf, NULL) == SHAKTI_MMAP_ERR_NULL, "NULL map rejected");
    CHECK(shakti_mem_map_parse_mb2(buf + 4, &map) == SHAKTI_MMAP_ERR_ALIGNMENT,
          "4-byte (non-8-byte) aligned buffer rejected");

    /* Corrupt total_size < 16 */
    write_u32_le(buf, 12U);
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_TOTAL_SIZE, "total_size < 16 rejected");

    /* Corrupt total_size > SHAKTI_MB2_INFO_MAX_BYTES */
    write_u32_le(buf, SHAKTI_MB2_INFO_MAX_BYTES + 8U);
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_TOTAL_SIZE, "oversized total_size rejected");
}

static void test_malformed_lengths_and_entry_sizes(void)
{
    uint64_t aligned_backing[64];
    uint8_t *buf = (uint8_t *)aligned_backing;
    struct shakti_mem_map map;

    /* 1. Invalid entry_size < 24 (e.g., 16) */
    (void)build_valid_mb2_three_regions(buf);
    write_u32_le(buf + 24U + 8U, 16U); /* entry_size field of mmap tag */
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_ENTRY_SIZE,
          "entry_size=16 (< 24) rejected");
    CHECK(map.count == 0U, "map benched on entry_size=16");

    /* 2. Invalid entry_size not a multiple of 8 (e.g., 28) */
    (void)build_valid_mb2_three_regions(buf);
    write_u32_le(buf + 24U + 8U, 28U);
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_ENTRY_SIZE,
          "entry_size=28 (not multiple of 8) rejected");

    /* 3. Truncated mmap tag payload: tag_size - 16 not divisible by entry_size (24) */
    (void)build_valid_mb2_three_regions(buf);
    write_u32_le(buf + 24U + 4U, 16U + 24U + 12U); /* 1.5 entries */
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_ENTRY_SIZE,
          "truncated entry record in mmap tag rejected");

    /* 4. Tag size exceeding total_size (truncated tag) */
    (void)build_valid_mb2_three_regions(buf);
    write_u32_le(buf + 24U + 4U, 200U); /* exceeds total_size=120 */
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_TAG_BOUNDS,
          "tag_size exceeding total_size rejected");

    /* 5. Missing end tag (overwrite end tag type=0 with type=1) */
    (void)build_valid_mb2_three_regions(buf);
    write_u32_le(buf + 112U, 1U);
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_MISSING_END,
          "missing end tag rejected");
    CHECK(map.count == 0U, "map benched when end tag is missing");

    /* 6. Missing mmap tag (overwrite mmap tag type=6 with type=99) */
    (void)build_valid_mb2_three_regions(buf);
    write_u32_le(buf + 24U, 99U);
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_MISSING_MMAP,
          "missing mmap tag rejected");
}

static void test_overflow_zero_length_and_overlap(void)
{
    uint64_t aligned_backing[64];
    uint8_t *buf = (uint8_t *)aligned_backing;
    struct shakti_mem_map map;

    /* 1. Zero-length region */
    (void)build_valid_mb2_three_regions(buf);
    write_u64_le(buf + 72U, 0ULL);
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_ZERO_LENGTH,
          "zero-length region rejected");
    CHECK(map.count == 0U, "map benched (count=0) on zero-length error");

    /* 2. 64-bit address wraparound: base = 0xFFFFFFFFFFFFF000, length = 0x2000 */
    (void)build_valid_mb2_three_regions(buf);
    write_u64_le(buf + 64U, 0xFFFFFFFFFFFFF000ULL);
    write_u64_le(buf + 72U, 0x2000ULL);
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_ADDR_OVERFLOW,
          "64-bit base+length wraparound rejected");
    CHECK(map.count == 0U, "map benched on overflow error");

    /* 3. Overlapping regions: make Entry 1 start at 0x00090000 (inside Entry 0: 0..0x0009FC00) */
    (void)build_valid_mb2_three_regions(buf);
    write_u64_le(buf + 64U, 0x00090000ULL);
    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_OVERLAP,
          "overlapping physical memory regions rejected");
    CHECK(map.count == 0U, "map benched on overlap error");
}

static void test_capacity_exhaustion(void)
{
    uint64_t aligned_backing[512];
    uint8_t *buf = (uint8_t *)aligned_backing;
    struct shakti_mem_map map;
    uint32_t num_entries = SHAKTI_MEM_MAP_MAX_ENTRIES + 1U; /* 65 entries */
    uint32_t mmap_size = 16U + num_entries * 24U;
    uint32_t off = 8U;
    uint32_t i;

    memset(buf, 0, sizeof(aligned_backing));
    write_u32_le(buf + off + 0U, SHAKTI_MB2_TAG_MMAP);
    write_u32_le(buf + off + 4U, mmap_size);
    write_u32_le(buf + off + 8U, 24U);
    write_u32_le(buf + off + 12U, 0U);
    off += 16U;

    for (i = 0U; i < num_entries; i++) {
        write_u64_le(buf + off + 0U, (uint64_t)i * 0x10000ULL);
        write_u64_le(buf + off + 8U, 0x10000ULL);
        write_u32_le(buf + off + 16U, SHAKTI_MMAP_TYPE_AVAILABLE);
        write_u32_le(buf + off + 20U, 0U);
        off += 24U;
    }

    write_u32_le(buf + off + 0U, SHAKTI_MB2_TAG_END);
    write_u32_le(buf + off + 4U, 8U);
    off += 8U;
    write_u32_le(buf + 0U, off);

    CHECK(shakti_mem_map_parse_mb2(buf, &map) == SHAKTI_MMAP_ERR_CAPACITY,
          "65 entries (> SHAKTI_MEM_MAP_MAX_ENTRIES=64) visibly fails with ERR_CAPACITY");
    CHECK(map.count == 0U, "map benched on capacity exhaustion");
}

int main(void)
{
    test_valid_parse_and_range_check();
    test_null_alignment_and_size_guards();
    test_malformed_lengths_and_entry_sizes();
    test_overflow_zero_length_and_overlap();
    test_capacity_exhaustion();

    printf("TEST_MEM_MAP: run=%d failed=%d status=%s\n",
           g_tests_run, g_tests_failed, (g_tests_failed == 0) ? "PASS" : "FAIL");
    return (g_tests_failed == 0) ? 0 : 1;
}
