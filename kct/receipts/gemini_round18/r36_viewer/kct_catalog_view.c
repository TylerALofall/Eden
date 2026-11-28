/*
 * kernel/kct_catalog_view.c
 *
 * Milestone S7 (Vote 18-3): Read-Only L1 KCT Catalog Viewer for Shakti OS.
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 */

#include "kct_catalog_view.h"

static int cat_put_slice(struct shakti_diag_buf *out, const char *s, size_t len)
{
    size_t i;
    for (i = 0U; i < len; i++) {
        if (!shakti_diag_putc(out, s[i])) {
            return 0;
        }
    }
    return 1;
}

static int cat_slice_eq(const char *a, size_t alen, const char *lit)
{
    size_t i = 0U;
    while (lit[i] != '\0') {
        if (i >= alen || a[i] != lit[i]) {
            return 0;
        }
        i++;
    }
    return (i == alen) ? 1 : 0;
}

static int cat_parse_u32_prefixed(const char *s, size_t len, const char *pfx, uint32_t *out)
{
    size_t i = 0U;
    uint64_t val = 0ULL;
    size_t digits = 0U;

    while (pfx[i] != '\0') {
        if (i >= len || s[i] != pfx[i]) {
            return 0;
        }
        i++;
    }
    if (i >= len) {
        return 0;
    }
    while (i < len) {
        if (s[i] < '0' || s[i] > '9') {
            return 0;
        }
        val = val * 10ULL + (uint64_t)(s[i] - '0');
        if (val > 0xFFFFFFFFULL) {
            return 0;
        }
        digits++;
        i++;
    }
    if (digits == 0U) {
        return 0;
    }
    *out = (uint32_t)val;
    return 1;
}

/* Split a line on " | " into up to max_fields slices. Returns field count, or 0 on overflow. */
static size_t cat_split_fields(const char *line, size_t llen,
                               const char **f_ptr, size_t *f_len, size_t max_fields)
{
    size_t count = 0U;
    size_t start = 0U;
    size_t i = 0U;

    while (i < llen) {
        if (i + 2U < llen && line[i] == ' ' && line[i + 1U] == '|' && line[i + 2U] == ' ') {
            if (count >= max_fields) {
                return 0U;
            }
            f_ptr[count] = line + start;
            f_len[count] = i - start;
            count++;
            i += 3U;
            start = i;
        } else {
            i++;
        }
    }
    if (count >= max_fields) {
        return 0U;
    }
    f_ptr[count] = line + start;
    f_len[count] = llen - start;
    count++;
    return count;
}

int shakti_cat_verify(const char *data, size_t len, struct shakti_cat_summary *out)
{
    struct shakti_cat_summary sum;
    size_t pos = 0U;
    int saw_total = 0;

    if (data == NULL || out == NULL || len == 0U) {
        return SHAKTI_CAT_ERR_NULL;
    }

    sum.words = 0U;
    sum.constants = 0U;
    sum.types = 0U;
    sum.dissolves = 0U;
    sum.atoms = 0U;
    sum.libs = 0U;
    sum.max_line = 0U;
    sum.total_lines = 0U;

    while (pos < len) {
        size_t lstart = pos;
        size_t llen = 0U;
        const char *fp[12];
        size_t fl[12];
        size_t nf;

        if (saw_total) {
            return SHAKTI_CAT_ERR_FORMAT;
        }

        while (pos < len && data[pos] != '\n') {
            unsigned char ch = (unsigned char)data[pos];
            if (ch < 32U || ch > 126U) {
                return SHAKTI_CAT_ERR_NONASCII;
            }
            pos++;
            llen++;
            if (llen > SHAKTI_CAT_LINE_CAP) {
                return SHAKTI_CAT_ERR_LINE_LEN;
            }
        }
        if (pos >= len || data[pos] != '\n') {
            return SHAKTI_CAT_ERR_LINE_LEN;
        }
        pos++; /* consume '\n' */

        if (llen == 0U) {
            return SHAKTI_CAT_ERR_FORMAT;
        }
        /* No trailing space */
        if (data[lstart + llen - 1U] == ' ') {
            return SHAKTI_CAT_ERR_FORMAT;
        }

        sum.total_lines++;
        nf = cat_split_fields(data + lstart, llen, fp, fl, 12U);
        if (nf == 0U) {
            return SHAKTI_CAT_ERR_FORMAT;
        }

        if (cat_slice_eq(fp[0], fl[0], "WORD")) {
            if (nf != 9U) {
                return SHAKTI_CAT_ERR_FORMAT;
            }
            sum.words++;
            if (cat_slice_eq(fp[3], fl[3], "CONSTANT")) {
                sum.constants++;
            } else if (cat_slice_eq(fp[3], fl[3], "TYPE")) {
                sum.types++;
            } else if (cat_slice_eq(fp[3], fl[3], "DISSOLVE")) {
                sum.dissolves++;
            } else {
                return SHAKTI_CAT_ERR_FORMAT;
            }
            if ((uint32_t)llen > sum.max_line) {
                sum.max_line = (uint32_t)llen;
            }
        } else if (cat_slice_eq(fp[0], fl[0], "ATOM")) {
            if (nf != 6U) {
                return SHAKTI_CAT_ERR_FORMAT;
            }
            sum.atoms++;
            if ((uint32_t)llen > sum.max_line) {
                sum.max_line = (uint32_t)llen;
            }
        } else if (cat_slice_eq(fp[0], fl[0], "LIB")) {
            if (nf != 4U) {
                return SHAKTI_CAT_ERR_FORMAT;
            }
            sum.libs++;
            if ((uint32_t)llen > sum.max_line) {
                sum.max_line = (uint32_t)llen;
            }
        } else if (cat_slice_eq(fp[0], fl[0], "TOTAL")) {
            uint32_t tw = 0U, ta = 0U, tl = 0U, tm = 0U;
            if (nf != 5U) {
                return SHAKTI_CAT_ERR_FORMAT;
            }
            if (!cat_parse_u32_prefixed(fp[1], fl[1], "words ", &tw) ||
                !cat_parse_u32_prefixed(fp[2], fl[2], "atoms ", &ta) ||
                !cat_parse_u32_prefixed(fp[3], fl[3], "libs ", &tl) ||
                !cat_parse_u32_prefixed(fp[4], fl[4], "max_line ", &tm)) {
                return SHAKTI_CAT_ERR_FORMAT;
            }
            if (tw != sum.words || ta != sum.atoms || tl != sum.libs || tm != sum.max_line) {
                return SHAKTI_CAT_ERR_TOTAL;
            }
            saw_total = 1;
        } else {
            return SHAKTI_CAT_ERR_FORMAT;
        }
    }

    if (!saw_total) {
        return SHAKTI_CAT_ERR_FORMAT;
    }
    *out = sum;
    return SHAKTI_CAT_OK;
}

int shakti_cat_find_word(const char *data, size_t len,
                         const char *word_name, struct shakti_diag_buf *out)
{
    size_t pos = 0U;

    if (data == NULL || word_name == NULL || out == NULL || word_name[0] == '\0') {
        return SHAKTI_CAT_ERR_NULL;
    }

    while (pos < len) {
        size_t lstart = pos;
        size_t llen = 0U;
        const char *fp[12];
        size_t fl[12];
        size_t nf;

        while (pos < len && data[pos] != '\n') {
            pos++;
            llen++;
            if (llen > SHAKTI_CAT_LINE_CAP) {
                return SHAKTI_CAT_ERR_LINE_LEN;
            }
        }
        if (pos < len && data[pos] == '\n') {
            pos++;
        }

        nf = cat_split_fields(data + lstart, llen, fp, fl, 12U);
        if (nf == 9U && cat_slice_eq(fp[0], fl[0], "WORD") &&
            cat_slice_eq(fp[4], fl[4], word_name)) {
            if (!shakti_diag_puts_bounded(out, "WORD ", 5U) ||
                !cat_put_slice(out, fp[4], fl[4]) ||
                !shakti_diag_puts_bounded(out, " kind=", 6U) ||
                !cat_put_slice(out, fp[3], fl[3]) ||
                !shakti_diag_puts_bounded(out, " val=", 5U) ||
                !cat_put_slice(out, fp[5], fl[5]) ||
                !shakti_diag_puts_bounded(out, " home=", 6U) ||
                !cat_put_slice(out, fp[6], fl[6]) ||
                !shakti_diag_puts_bounded(out, "\r\n", 2U)) {
                return SHAKTI_CAT_ERR_BUF;
            }
            return SHAKTI_CAT_OK;
        }
    }
    return SHAKTI_CAT_ERR_NOT_FOUND;
}

int shakti_cat_find_atom(const char *data, size_t len,
                         const char *atom_name, struct shakti_diag_buf *out)
{
    size_t pos = 0U;

    if (data == NULL || atom_name == NULL || out == NULL || atom_name[0] == '\0') {
        return SHAKTI_CAT_ERR_NULL;
    }

    while (pos < len) {
        size_t lstart = pos;
        size_t llen = 0U;
        const char *fp[12];
        size_t fl[12];
        size_t nf;

        while (pos < len && data[pos] != '\n') {
            pos++;
            llen++;
            if (llen > SHAKTI_CAT_LINE_CAP) {
                return SHAKTI_CAT_ERR_LINE_LEN;
            }
        }
        if (pos < len && data[pos] == '\n') {
            pos++;
        }

        nf = cat_split_fields(data + lstart, llen, fp, fl, 12U);
        if (nf == 6U && cat_slice_eq(fp[0], fl[0], "ATOM") &&
            cat_slice_eq(fp[1], fl[1], atom_name)) {
            if (!shakti_diag_puts_bounded(out, "ATOM ", 5U) ||
                !cat_put_slice(out, fp[1], fl[1]) ||
                !shakti_diag_puts_bounded(out, " ", 1U) ||
                !cat_put_slice(out, fp[2], fl[2]) ||
                !shakti_diag_puts_bounded(out, " ", 1U) ||
                !cat_put_slice(out, fp[3], fl[3]) ||
                !shakti_diag_puts_bounded(out, " ", 1U) ||
                !cat_put_slice(out, fp[4], fl[4]) ||
                !shakti_diag_puts_bounded(out, "\r\n", 2U)) {
                return SHAKTI_CAT_ERR_BUF;
            }
            return SHAKTI_CAT_OK;
        }
    }
    return SHAKTI_CAT_ERR_NOT_FOUND;
}

int shakti_cat_format_summary(const struct shakti_cat_summary *sum,
                              struct shakti_diag_buf *out)
{
    if (sum == NULL || out == NULL) {
        return SHAKTI_CAT_ERR_NULL;
    }
    if (!shakti_diag_puts_bounded(out, "CATALOG: words=", 15U) ||
        !shakti_diag_put_u64(out, (uint64_t)sum->words) ||
        !shakti_diag_puts_bounded(out, " (const=", 8U) ||
        !shakti_diag_put_u64(out, (uint64_t)sum->constants) ||
        !shakti_diag_puts_bounded(out, " type=", 6U) ||
        !shakti_diag_put_u64(out, (uint64_t)sum->types) ||
        !shakti_diag_puts_bounded(out, " dissolve=", 10U) ||
        !shakti_diag_put_u64(out, (uint64_t)sum->dissolves) ||
        !shakti_diag_puts_bounded(out, ") atoms=", 8U) ||
        !shakti_diag_put_u64(out, (uint64_t)sum->atoms) ||
        !shakti_diag_puts_bounded(out, " libs=", 6U) ||
        !shakti_diag_put_u64(out, (uint64_t)sum->libs) ||
        !shakti_diag_puts_bounded(out, " max_line=", 10U) ||
        !shakti_diag_put_u64(out, (uint64_t)sum->max_line) ||
        !shakti_diag_puts_bounded(out, "\r\n", 2U)) {
        return SHAKTI_CAT_ERR_BUF;
    }
    return SHAKTI_CAT_OK;
}
