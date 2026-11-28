/*
 * tests/test_kct_catalog_view.c
 *
 * Host test & adversarial breaker suite for the Read-Only L1 Catalog Viewer.
 * Verifies valid synthetic catalogs, negative/malformed inputs, and (when a
 * path is passed via argv[1]) the live r36 KCT_CATALOG.txt (310/3/12/382).
 */

#include <stdio.h>
#include <string.h>
#include "kct_catalog_view.h"

static uint32_t g_run = 0U;
static uint32_t g_failed = 0U;

#define CHECK(cond, msg) do { \
    g_run++; \
    if (!(cond)) { \
        g_failed++; \
        printf("FAIL: %s (line %d)\n", (msg), __LINE__); \
    } \
} while (0)

static const char VALID_SAMPLE[] =
    "WORD | kct/menu/sec1.c | 3 | CONSTANT | EINVAL | 22 | errno.h | UAPI | fnv 1 2\n"
    "WORD | kct/menu/sec1.c | 5 | TYPE | size_t | unsigned long | stddef.h | UAPI | fnv 3 4\n"
    "WORD | kct/menu/sec1.c | 7 | DISSOLVE | const |  | C99 | ruled | fnv 5 6\n"
    "ATOM | kct_fdinfo | door sys_fstat | receipt 2725387075 1720595564 | text kct/menu/kct_approved_fdinfo.m0 3977 | fnv 2725387075 1720595564\n"
    "LIB | strlen | kct_strlen | kct/lib/kct_strlen.c\n"
    "TOTAL | words 3 | atoms 1 | libs 1 | max_line 138\n";

int main(int argc, char **argv)
{
    struct shakti_cat_summary sum;
    struct shakti_diag_buf diag;
    char diag_mem[512];
    char big_line[1100];

    /* 1. Null and empty checks */
    CHECK(shakti_cat_verify(NULL, 10U, &sum) == SHAKTI_CAT_ERR_NULL, "null data rejected");
    CHECK(shakti_cat_verify(VALID_SAMPLE, 0U, &sum) == SHAKTI_CAT_ERR_NULL, "zero len rejected");
    CHECK(shakti_cat_verify(VALID_SAMPLE, strlen(VALID_SAMPLE), NULL) == SHAKTI_CAT_ERR_NULL, "null out rejected");

    /* 2. Valid sample */
    CHECK(shakti_cat_verify(VALID_SAMPLE, strlen(VALID_SAMPLE), &sum) == SHAKTI_CAT_OK, "valid sample passes");
    CHECK(sum.words == 3U && sum.constants == 1U && sum.types == 1U && sum.dissolves == 1U, "sample word counts");
    CHECK(sum.atoms == 1U && sum.libs == 1U && sum.max_line == 138U, "sample atom/lib/max_line");

    shakti_diag_init(&diag, diag_mem, sizeof(diag_mem));
    CHECK(shakti_cat_format_summary(&sum, &diag) == SHAKTI_CAT_OK, "format summary");
    CHECK(strstr(diag_mem, "words=3") != NULL && strstr(diag_mem, "max_line=138") != NULL, "summary text");

    /* 3. Lookups */
    shakti_diag_init(&diag, diag_mem, sizeof(diag_mem));
    CHECK(shakti_cat_find_word(VALID_SAMPLE, strlen(VALID_SAMPLE), "EINVAL", &diag) == SHAKTI_CAT_OK, "find EINVAL");
    CHECK(strstr(diag_mem, "WORD EINVAL kind=CONSTANT val=22 home=errno.h") != NULL, "EINVAL output");

    shakti_diag_init(&diag, diag_mem, sizeof(diag_mem));
    CHECK(shakti_cat_find_word(VALID_SAMPLE, strlen(VALID_SAMPLE), "NO_SUCH_WORD", &diag) == SHAKTI_CAT_ERR_NOT_FOUND, "missing word");

    shakti_diag_init(&diag, diag_mem, sizeof(diag_mem));
    CHECK(shakti_cat_find_atom(VALID_SAMPLE, strlen(VALID_SAMPLE), "kct_fdinfo", &diag) == SHAKTI_CAT_OK, "find kct_fdinfo");
    CHECK(strstr(diag_mem, "door sys_fstat") != NULL && strstr(diag_mem, "2725387075 1720595564") != NULL, "atom output");

    /* 4. Negative controls (18-2c breaker probes) */
    {
        const char *bad_total =
            "WORD | a | 1 | CONSTANT | X | 1 | h | s | fnv 1 2\n"
            "TOTAL | words 2 | atoms 0 | libs 0 | max_line 49\n";
        CHECK(shakti_cat_verify(bad_total, strlen(bad_total), &sum) == SHAKTI_CAT_ERR_TOTAL, "mismatched TOTAL rejected");
    }
    {
        const char *bad_nonascii =
            "WORD | a | 1 | CONSTANT | X | \x80 | h | s | fnv 1 2\n"
            "TOTAL | words 1 | atoms 0 | libs 0 | max_line 49\n";
        CHECK(shakti_cat_verify(bad_nonascii, strlen(bad_nonascii), &sum) == SHAKTI_CAT_ERR_NONASCII, "non-ASCII rejected");
    }
    {
        const char *trailing_after_total =
            "TOTAL | words 0 | atoms 0 | libs 0 | max_line 0\n"
            "LIB | a | b | c\n";
        CHECK(shakti_cat_verify(trailing_after_total, strlen(trailing_after_total), &sum) == SHAKTI_CAT_ERR_FORMAT, "line after TOTAL rejected");
    }
    {
        const char *bad_trail_space =
            "TOTAL | words 0 | atoms 0 | libs 0 | max_line 0 \n";
        CHECK(shakti_cat_verify(bad_trail_space, strlen(bad_trail_space), &sum) == SHAKTI_CAT_ERR_FORMAT, "trailing space rejected");
    }
    {
        memset(big_line, 'A', 1025U);
        big_line[1025] = '\n';
        big_line[1026] = '\0';
        CHECK(shakti_cat_verify(big_line, 1026U, &sum) == SHAKTI_CAT_ERR_LINE_LEN, "1025-byte line rejected");
    }

    /* 5. Optional live r36 KCT_CATALOG.txt check when path passed */
    if (argc >= 2) {
        static char file_buf[131072];
        FILE *fp = fopen(argv[1], "rb");
        size_t nread = 0U;
        CHECK(fp != NULL, "open live KCT_CATALOG.txt");
        if (fp != NULL) {
            nread = fread(file_buf, 1U, sizeof(file_buf), fp);
            fclose(fp);
            CHECK(nread > 0U && nread < sizeof(file_buf), "read live KCT_CATALOG.txt");
            CHECK(shakti_cat_verify(file_buf, nread, &sum) == SHAKTI_CAT_OK, "verify live r36 KCT_CATALOG.txt");
            CHECK(sum.words == 310U && sum.constants == 264U && sum.types == 42U && sum.dissolves == 4U, "live 310 words");
            CHECK(sum.atoms == 3U && sum.libs == 12U && sum.max_line == 382U && sum.total_lines == 326U, "live 3 atoms 12 libs 382 max_line");

            shakti_diag_init(&diag, diag_mem, sizeof(diag_mem));
            CHECK(shakti_cat_find_word(file_buf, nread, "KCT_FDINFO_CAP", &diag) == SHAKTI_CAT_OK, "live lookup KCT_FDINFO_CAP");
            shakti_diag_init(&diag, diag_mem, sizeof(diag_mem));
            CHECK(shakti_cat_find_atom(file_buf, nread, "kct_arg", &diag) == SHAKTI_CAT_OK, "live lookup kct_arg");
        }
    }

    printf("TEST_KCT_CATALOG_VIEW: run=%u failed=%u status=%s\n",
           g_run, g_failed, g_failed == 0U ? "PASS" : "FAIL");
    return g_failed == 0U ? 0 : 1;
}
