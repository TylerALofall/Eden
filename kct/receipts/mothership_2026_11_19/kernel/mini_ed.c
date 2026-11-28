/*
 * kernel/mini_ed.c
 *
 * Milestone 4 Task 2 (M4-T2): Accessible, line-oriented, zero-heap mini editor.
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 */

#include "mini_ed.h"

static int ed_validate_and_len(const char *s, size_t *out_len)
{
    size_t n = 0U;
    if (s == NULL || out_len == NULL) {
        return SHAKTI_ED_ERR_NULL;
    }
    while (s[n] != '\0') {
        uint8_t c = (uint8_t)s[n];
        if (n + 1U >= SHAKTI_ED_LINE_CAP) {
            return SHAKTI_ED_ERR_TOOLONG;
        }
        /* Strictly 7-bit printable ASCII or horizontal tab (9) */
        if (c > 126U || (c < 32U && c != 9U)) {
            return SHAKTI_ED_ERR_NONASCII;
        }
        n++;
    }
    *out_len = n;
    return SHAKTI_ED_OK;
}

static void ed_copy_line(char *dst, const char *src, size_t len)
{
    size_t i;
    for (i = 0U; i < len; i++) {
        dst[i] = src[i];
    }
    for (i = len; i < SHAKTI_ED_LINE_CAP; i++) {
        dst[i] = '\0';
    }
}

static size_t ed_str_len(const char *s)
{
    size_t n = 0U;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

void shakti_ed_init(struct shakti_mini_ed *ed)
{
    uint32_t i;
    if (ed == NULL) {
        return;
    }
    ed->line_count = 0U;
    ed->cursor_line = 0U;
    ed->dirty = 0U;
    for (i = 0U; i < SHAKTI_ED_MAX_LINES; i++) {
        ed_copy_line(ed->lines[i], "", 0U);
    }
}

int shakti_ed_append(struct shakti_mini_ed *ed, const char *text)
{
    size_t len = 0U;
    int rc;
    if (ed == NULL || text == NULL) {
        return SHAKTI_ED_ERR_NULL;
    }
    if (ed->line_count >= SHAKTI_ED_MAX_LINES) {
        return SHAKTI_ED_ERR_FULL;
    }
    rc = ed_validate_and_len(text, &len);
    if (rc != SHAKTI_ED_OK) {
        return rc;
    }
    ed_copy_line(ed->lines[ed->line_count], text, len);
    ed->line_count++;
    ed->cursor_line = ed->line_count;
    ed->dirty = 1U;
    return SHAKTI_ED_OK;
}

int shakti_ed_replace(struct shakti_mini_ed *ed, uint32_t line_no_1based, const char *text)
{
    size_t len = 0U;
    int rc;
    if (ed == NULL || text == NULL) {
        return SHAKTI_ED_ERR_NULL;
    }
    if (line_no_1based == 0U || line_no_1based > ed->line_count) {
        return SHAKTI_ED_ERR_RANGE;
    }
    rc = ed_validate_and_len(text, &len);
    if (rc != SHAKTI_ED_OK) {
        return rc;
    }
    ed_copy_line(ed->lines[line_no_1based - 1U], text, len);
    ed->cursor_line = line_no_1based;
    ed->dirty = 1U;
    return SHAKTI_ED_OK;
}

int shakti_ed_delete(struct shakti_mini_ed *ed, uint32_t line_no_1based)
{
    uint32_t i;
    if (ed == NULL) {
        return SHAKTI_ED_ERR_NULL;
    }
    if (line_no_1based == 0U || line_no_1based > ed->line_count) {
        return SHAKTI_ED_ERR_RANGE;
    }
    for (i = line_no_1based - 1U; i + 1U < ed->line_count; i++) {
        size_t next_len = ed_str_len(ed->lines[i + 1U]);
        ed_copy_line(ed->lines[i], ed->lines[i + 1U], next_len);
    }
    ed->line_count--;
    ed_copy_line(ed->lines[ed->line_count], "", 0U);
    if (ed->line_count == 0U) {
        ed->cursor_line = 0U;
    } else if (ed->cursor_line > ed->line_count) {
        ed->cursor_line = ed->line_count;
    }
    ed->dirty = 1U;
    return SHAKTI_ED_OK;
}

int shakti_ed_format_list(const struct shakti_mini_ed *ed, struct shakti_diag_buf *out)
{
    uint32_t i;
    if (ed == NULL || out == NULL) {
        return SHAKTI_ED_ERR_NULL;
    }
    if (ed->line_count == 0U) {
        if (!shakti_diag_puts_bounded(out, "ED: empty (0 lines)\r\n", 21U)) {
            return SHAKTI_ED_ERR_BUF;
        }
        return SHAKTI_ED_OK;
    }
    for (i = 0U; i < ed->line_count; i++) {
        size_t len = ed_str_len(ed->lines[i]);
        if (!shakti_diag_put_u64(out, (uint64_t)(i + 1U)) ||
            !shakti_diag_puts_bounded(out, ": ", 2U) ||
            !shakti_diag_puts_bounded(out, ed->lines[i], len) ||
            !shakti_diag_puts_bounded(out, "\r\n", 2U)) {
            return SHAKTI_ED_ERR_BUF;
        }
    }
    return SHAKTI_ED_OK;
}

int shakti_ed_export_text(const struct shakti_mini_ed *ed, char *out_buf, size_t out_cap, size_t *out_len)
{
    uint32_t i;
    size_t pos = 0U;
    if (ed == NULL || out_buf == NULL || out_cap == 0U || out_len == NULL) {
        return SHAKTI_ED_ERR_NULL;
    }
    out_buf[0] = '\0';
    for (i = 0U; i < ed->line_count; i++) {
        size_t j = 0U;
        while (ed->lines[i][j] != '\0') {
            if (pos + 2U >= out_cap) {
                return SHAKTI_ED_ERR_BUF;
            }
            out_buf[pos++] = ed->lines[i][j++];
        }
        if (pos + 1U >= out_cap) {
            return SHAKTI_ED_ERR_BUF;
        }
        out_buf[pos++] = '\n';
    }
    out_buf[pos] = '\0';
    *out_len = pos;
    return SHAKTI_ED_OK;
}
