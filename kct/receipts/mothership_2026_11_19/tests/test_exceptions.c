#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "exceptions.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define CHECK(cond, msg) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg)); \
    } \
} while (0)

static void test_mnemonics_and_error_code_table(void)
{
    uint64_t v;

    CHECK(strcmp(shakti_exc_mnemonic(0ULL), "#DE") == 0, "vec 0 is #DE");
    CHECK(strcmp(shakti_exc_mnemonic(6ULL), "#UD") == 0, "vec 6 is #UD");
    CHECK(strcmp(shakti_exc_mnemonic(8ULL), "#DF") == 0, "vec 8 is #DF");
    CHECK(strcmp(shakti_exc_mnemonic(13ULL), "#GP") == 0, "vec 13 is #GP");
    CHECK(strcmp(shakti_exc_mnemonic(14ULL), "#PF") == 0, "vec 14 is #PF");
    CHECK(strcmp(shakti_exc_mnemonic(32ULL), "#UNK") == 0, "vec 32 out of range is #UNK");
    CHECK(strcmp(shakti_exc_mnemonic(UINT64_MAX), "#UNK") == 0, "vec UINT64_MAX is #UNK");

    for (v = 0ULL; v < SHAKTI_EXC_MAX_VECTORS; v++) {
        int expected_err = (v == 8ULL || v == 10ULL || v == 11ULL || v == 12ULL ||
                            v == 13ULL || v == 14ULL || v == 17ULL || v == 21ULL ||
                            v == 29ULL || v == 30ULL) ? 1 : 0;
        CHECK(shakti_exc_has_error_code(v) == expected_err, "error code classification");
    }
    CHECK(shakti_exc_has_error_code(32ULL) == 0, "vec 32 has no error code");
}

static void test_frame_formatting_and_guards(void)
{
    struct shakti_exc_frame frame;
    struct shakti_diag_buf buf;
    char guard_area[256];
    char small_backing[32];
    size_t i;

    memset(&frame, 0, sizeof(frame));
    frame.vector = 14ULL;
    frame.err_code = 0x0000000000000002ULL;
    frame.rip = 0x0000000000101234ULL;
    frame.rsp = 0x000000000010D200ULL;
    frame.cs = 0x08ULL;
    frame.rflags = 0x0000000000000002ULL;

    /* NULL guards */
    CHECK(shakti_diag_init(&buf, guard_area, sizeof(guard_area)) == 1, "init buf");
    CHECK(shakti_exc_format_record(NULL, 0ULL, &buf) == 0, "NULL frame rejected");
    CHECK(shakti_exc_format_record(&frame, 0ULL, NULL) == 0, "NULL out buf rejected");

    /* Guarded slice [2..253] */
    for (i = 0U; i < sizeof(guard_area); i++) {
        guard_area[i] = (char)0x5A;
    }
    CHECK(shakti_diag_init(&buf, &guard_area[2], 250U) == 1, "init guarded buf");
    CHECK(shakti_exc_format_record(&frame, 0x00000000DEADBEEFULL, &buf) == 1,
          "format #PF record fits");
    CHECK(strcmp(buf.data,
          "EXC: vec=14 (#PF) err=0x0000000000000002 rip=0x0000000000101234 "
          "rsp=0x000000000010D200 cs=0x0000000000000008 rflags=0x0000000000000002 "
          "cr2=0x00000000DEADBEEF\r\n") == 0,
          "exact plain-text #PF exception record");
    CHECK(guard_area[0] == (char)0x5A && guard_area[1] == (char)0x5A, "pre-canary intact");
    CHECK(guard_area[252] == (char)0x5A && guard_area[253] == (char)0x5A, "post-canary intact");

    /* Truncation on small 32-byte buffer */
    CHECK(shakti_diag_init(&buf, small_backing, sizeof(small_backing)) == 1, "init small buf");
    CHECK(shakti_exc_format_record(&frame, 0ULL, &buf) == 0, "truncates cleanly on 32B buf");
    CHECK(buf.truncated == 1 && small_backing[31] == '\0', "small buf NUL terminated");
}

int main(void)
{
    test_mnemonics_and_error_code_table();
    test_frame_formatting_and_guards();

    printf("TEST_EXCEPTIONS: run=%d failed=%d status=%s\n",
           g_tests_run, g_tests_failed, (g_tests_failed == 0) ? "PASS" : "FAIL");
    return (g_tests_failed == 0) ? 0 : 1;
}
