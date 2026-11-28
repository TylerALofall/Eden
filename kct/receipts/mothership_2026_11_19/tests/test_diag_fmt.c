#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include "diag_fmt.h"
#include "boot_info.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define CHECK(cond, msg) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg)); \
    } \
} while (0)

static void test_init_and_null_guards(void)
{
    struct shakti_diag_buf buf;
    char backing[16];

    CHECK(shakti_diag_init(NULL, backing, sizeof(backing)) == 0, "init NULL buf must fail");
    CHECK(shakti_diag_init(&buf, NULL, sizeof(backing)) == 0, "init NULL backing must fail");
    CHECK(buf.truncated == 1 && buf.cap == 0U, "failed init marks truncated");
    CHECK(shakti_diag_init(&buf, backing, 0U) == 0, "init cap=0 must fail");
    CHECK(shakti_diag_putc(&buf, 'A') == 0, "putc on cap=0 must fail");
    CHECK(buf.dropped_bytes == 1U, "putc on cap=0 increments dropped_bytes");

    CHECK(shakti_diag_init(&buf, backing, 1U) == 1, "init cap=1 succeeds (NUL only)");
    CHECK(backing[0] == '\0', "cap=1 is NUL terminated");
    CHECK(shakti_diag_putc(&buf, 'X') == 0, "putc on cap=1 must fail and keep NUL");
    CHECK(backing[0] == '\0' && buf.truncated == 1 && buf.dropped_bytes == 1U,
          "cap=1 preserves NUL and records drop");
}

static void test_exact_capacity_and_canary(void)
{
    struct shakti_diag_buf buf;
    char guard_area[12];
    size_t i;

    for (i = 0U; i < sizeof(guard_area); i++) {
        guard_area[i] = (char)0x5A; /* Canary byte 'Z' */
    }

    /* Give diag_buf 6 bytes at offset 2..7 (5 chars + NUL) */
    CHECK(shakti_diag_init(&buf, &guard_area[2], 6U) == 1, "init 6-byte region");
    CHECK(shakti_diag_puts_bounded(&buf, "HELLO", 10U) == 1, "exact 5-char fit");
    CHECK(buf.len == 5U && buf.truncated == 0 && buf.dropped_bytes == 0U, "exact fit metadata");
    CHECK(strcmp(&guard_area[2], "HELLO") == 0, "exact fit content");

    /* Attempt 1 extra char */
    CHECK(shakti_diag_putc(&buf, '!') == 0, "6th char must fail");
    CHECK(buf.truncated == 1 && buf.dropped_bytes == 1U, "6th char marks truncated");
    CHECK(strcmp(&guard_area[2], "HELLO") == 0, "buffer content preserved on overflow");

    /* Verify canary bytes before and after were untouched */
    CHECK(guard_area[0] == (char)0x5A && guard_area[1] == (char)0x5A, "pre-canary intact");
    CHECK(guard_area[8] == (char)0x5A && guard_area[9] == (char)0x5A, "post-canary intact");
}

static void test_unterminated_string_bound(void)
{
    struct shakti_diag_buf buf;
    char backing[32];
    char raw_no_nul[8] = { 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H' };

    CHECK(shakti_diag_init(&buf, backing, sizeof(backing)) == 1, "init 32-byte buf");
    /* Limit scan to 4 chars; raw_no_nul[4] is 'E' != '\0', so it must flag truncation */
    CHECK(shakti_diag_puts_bounded(&buf, raw_no_nul, 4U) == 0,
          "unterminated string exceeding max_chars must return 0");
    CHECK(buf.truncated == 1 && buf.len == 4U, "stored 4 chars and flagged truncated");
    CHECK(strcmp(buf.data, "ABCD") == 0, "stored exact prefix ABCD");
}

static void test_integer_extremes(void)
{
    struct shakti_diag_buf buf;
    char backing[64];

    CHECK(shakti_diag_init(&buf, backing, sizeof(backing)) == 1, "init u64/i64 buf");
    CHECK(shakti_diag_put_u64(&buf, 0ULL) == 1, "u64 0");
    CHECK(shakti_diag_putc(&buf, ' ') == 1, "space");
    CHECK(shakti_diag_put_u64(&buf, UINT64_MAX) == 1, "UINT64_MAX");
    CHECK(shakti_diag_putc(&buf, ' ') == 1, "space");
    CHECK(shakti_diag_put_i64(&buf, INT64_MIN) == 1, "INT64_MIN");
    CHECK(shakti_diag_putc(&buf, ' ') == 1, "space");
    CHECK(shakti_diag_put_i64(&buf, INT64_MAX) == 1, "INT64_MAX");

    CHECK(strcmp(buf.data, "0 18446744073709551615 -9223372036854775808 9223372036854775807") == 0,
          "exact formatting of 0, UINT64_MAX, INT64_MIN, INT64_MAX");

    CHECK(shakti_diag_init(&buf, backing, sizeof(backing)) == 1, "re-init for hex64");
    CHECK(shakti_diag_put_hex64(&buf, 0xE85250D636D76289ULL) == 1, "hex64 full");
    CHECK(strcmp(buf.data, "0xE85250D636D76289") == 0, "hex64 exact output");
}

static void test_panic_formatting_and_truncation(void)
{
    struct shakti_diag_buf buf;
    char full_backing[128];
    char small_backing[32];
    char tiny_backing[6];

    /* 1. Normal panic fit */
    CHECK(shakti_diag_init(&buf, full_backing, sizeof(full_backing)) == 1, "init full panic");
    CHECK(shakti_diag_format_panic(&buf, "kernel/kmain.c", 42U, 0xB0070001ULL, "bad magic") == 1,
          "full panic fits");
    CHECK(strcmp(buf.data,
          "PANIC: file=kernel/kmain.c line=42 code=0x00000000B0070001 reason=bad magic\r\n") == 0,
          "exact full panic record");

    /* 2. Truncated panic in 32-byte buffer must end with " [TRUNC]\r\n" */
    CHECK(shakti_diag_init(&buf, small_backing, sizeof(small_backing)) == 1, "init small panic");
    CHECK(shakti_diag_format_panic(&buf, "kernel/kmain.c", 42U, 0xB0070001ULL, "bad magic") == 0,
          "small panic returns 0 on truncation");
    CHECK(buf.truncated == 1 && buf.len == 31U, "small panic length is cap-1");
    CHECK(strstr(buf.data, " [TRUNC]\r\n") != NULL, "small panic ends with visible [TRUNC] marker");

    /* 3. Tiny 6-byte buffer must end with "!\r\n" */
    CHECK(shakti_diag_init(&buf, tiny_backing, sizeof(tiny_backing)) == 1, "init tiny panic");
    CHECK(shakti_diag_format_panic(&buf, "k.c", 1U, 1ULL, "x") == 0, "tiny panic truncates");
    CHECK(strcmp(buf.data + 2, "!\r\n") == 0, "tiny panic ends with '!\\r\\n'");
}

static void test_boot_info_validation(void)
{
    struct shakti_boot_info info;

    CHECK(shakti_boot_info_validate(NULL) == 0, "NULL boot_info rejected");

    info.bootloader_magic = SHAKTI_MB2_BOOTLOADER_MAGIC;
    info.loader_kind = SHAKTI_BOOT_LOADER_MULTIBOOT2;
    info.boot_info_phys = 0x00009000ULL;
    info.kernel_phys_start = 0x00100000ULL;
    info.kernel_phys_end = 0x00108000ULL;
    info.stack_bottom_phys = 0x00104000ULL;
    info.stack_top_phys = 0x00108000ULL;

    CHECK(shakti_boot_info_validate(&info) == 1, "valid Multiboot2 info accepted");

    /* Corrupt magic */
    info.bootloader_magic = 0xDEADBEEFU;
    CHECK(shakti_boot_info_validate(&info) == 0, "wrong Multiboot2 magic rejected");
    info.bootloader_magic = SHAKTI_MB2_BOOTLOADER_MAGIC;

    /* Unaligned or zero boot_info_phys */
    info.boot_info_phys = 0ULL;
    CHECK(shakti_boot_info_validate(&info) == 0, "zero boot_info_phys rejected");
    info.boot_info_phys = 0x00009004ULL;
    CHECK(shakti_boot_info_validate(&info) == 0, "4-byte aligned (not 8-byte) boot_info_phys rejected");
    info.boot_info_phys = 0x00009000ULL;

    /* Misalign stack_top_phys */
    info.stack_top_phys = 0x00108008ULL;
    CHECK(shakti_boot_info_validate(&info) == 0, "non-16-byte-aligned stack rejected");

    /* Stack outside kernel_phys_end */
    info.stack_top_phys = 0x00109000ULL;
    CHECK(shakti_boot_info_validate(&info) == 0, "stack_top exceeding kernel_phys_end rejected");

    /* Stack too small (< 4096 bytes) */
    info.stack_top_phys = info.stack_bottom_phys + 2048ULL;
    CHECK(shakti_boot_info_validate(&info) == 0, "undersized stack rejected");

    /* Inverted kernel start/end */
    info.stack_top_phys = 0x00108000ULL;
    info.kernel_phys_end = info.kernel_phys_start;
    CHECK(shakti_boot_info_validate(&info) == 0, "zero-size kernel range rejected");
}

int main(void)
{
    test_init_and_null_guards();
    test_exact_capacity_and_canary();
    test_unterminated_string_bound();
    test_integer_extremes();
    test_panic_formatting_and_truncation();
    test_boot_info_validation();

    printf("TEST_DIAG_FMT: run=%d failed=%d status=%s\n",
           g_tests_run, g_tests_failed, (g_tests_failed == 0) ? "PASS" : "FAIL");
    return (g_tests_failed == 0) ? 0 : 1;
}
