/*
 * tests/test_mini_ed.c
 * Adversarial host C99 tests for M4-T2 accessible zero-heap mini editor.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "mini_ed.h"

static int g_run = 0;
static int g_failed = 0;

static void check(int cond, const char *name)
{
    g_run++;
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", name);
        g_failed++;
    }
}

int main(void)
{
    struct shakti_mini_ed ed;
    struct shakti_diag_buf out;
    char backing[512];
    char exp[512];
    size_t exp_len = 0U;
    char bad_utf8[4] = { 'h', 'i', (char)0xE2, '\0' };
    char long_line[SHAKTI_ED_LINE_CAP + 4U];
    uint32_t i;

    shakti_ed_init(&ed);
    check(ed.line_count == 0U && ed.cursor_line == 0U, "init empty");

    /* Empty listing */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init empty");
    check(shakti_ed_format_list(&ed, &out) == SHAKTI_ED_OK, "format empty ok");
    check(strstr(out.data, "ED: empty") != NULL, "empty message clear");

    /* Reject non-ASCII (7-bit KCT rule) and oversize line */
    check(shakti_ed_append(&ed, bad_utf8) == SHAKTI_ED_ERR_NONASCII, "reject non-ASCII");
    memset(long_line, 'A', sizeof(long_line) - 1U);
    long_line[sizeof(long_line) - 1U] = '\0';
    check(shakti_ed_append(&ed, long_line) == SHAKTI_ED_ERR_TOOLONG, "reject oversize line");

    /* Append, replace, delete, export */
    check(shakti_ed_append(&ed, "long kct_id(long x) {") == SHAKTI_ED_OK, "append line 1");
    check(shakti_ed_append(&ed, "\treturn x;") == SHAKTI_ED_OK, "append line 2 with tab");
    check(shakti_ed_append(&ed, "}") == SHAKTI_ED_OK, "append line 3");
    check(ed.line_count == 3U && ed.cursor_line == 3U, "count 3");

    check(shakti_ed_replace(&ed, 0U, "bad") == SHAKTI_ED_ERR_RANGE, "reject replace line 0");
    check(shakti_ed_replace(&ed, 4U, "bad") == SHAKTI_ED_ERR_RANGE, "reject replace line 4");
    check(shakti_ed_replace(&ed, 2U, "\treturn x + 1;") == SHAKTI_ED_OK, "replace line 2");

    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init list");
    check(shakti_ed_format_list(&ed, &out) == SHAKTI_ED_OK, "format 3 lines");
    check(strstr(out.data, "2: \treturn x + 1;") != NULL, "replaced line appears");

    check(shakti_ed_delete(&ed, 2U) == SHAKTI_ED_OK && ed.line_count == 2U, "delete line 2");
    check(shakti_ed_export_text(&ed, exp, sizeof(exp), &exp_len) == SHAKTI_ED_OK, "export text");
    check(strcmp(exp, "long kct_id(long x) {\n}\n") == 0, "exported text exact");

    /* Saturation: fill to 64 lines, 65th must fail visibly */
    for (i = ed.line_count; i < SHAKTI_ED_MAX_LINES; i++) {
        check(shakti_ed_append(&ed, "line") == SHAKTI_ED_OK, "fill line");
    }
    check(shakti_ed_append(&ed, "overflow") == SHAKTI_ED_ERR_FULL, "reject 65th line visibly");

    printf("TEST_MINI_ED: run=%d failed=%d status=%s\n",
           g_run, g_failed, (g_failed == 0) ? "PASS" : "FAIL");
    return (g_failed == 0) ? 0 : 1;
}
