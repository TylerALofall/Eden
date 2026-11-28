/*
 * include/kct_catalog_view.h
 *
 * Milestone S7 (Vote 18-3): Read-Only L1 KCT Catalog Viewer for Shakti OS.
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 *
 * Strictly read-only: inspects a caller-supplied KCT_CATALOG.txt byte buffer
 * (max 1024 bytes per line), verifies 7-bit cleanliness, field structure, and
 * TOTAL line counts/max_line, and supports bounded read-only lookups.
 */

#ifndef SHAKTI_KCT_CATALOG_VIEW_H
#define SHAKTI_KCT_CATALOG_VIEW_H

#include <stddef.h>
#include <stdint.h>
#include "diag_fmt.h"

#define SHAKTI_CAT_LINE_CAP       1024U

#define SHAKTI_CAT_OK             0
#define SHAKTI_CAT_ERR_NULL       (-1)
#define SHAKTI_CAT_ERR_NONASCII   (-2)
#define SHAKTI_CAT_ERR_LINE_LEN   (-3)
#define SHAKTI_CAT_ERR_FORMAT     (-4)
#define SHAKTI_CAT_ERR_TOTAL      (-5)
#define SHAKTI_CAT_ERR_NOT_FOUND  (-6)
#define SHAKTI_CAT_ERR_BUF        (-7)

struct shakti_cat_summary {
    uint32_t words;
    uint32_t constants;
    uint32_t types;
    uint32_t dissolves;
    uint32_t atoms;
    uint32_t libs;
    uint32_t max_line;
    uint32_t total_lines;
};

int shakti_cat_verify(const char *data, size_t len, struct shakti_cat_summary *out);

int shakti_cat_find_word(const char *data, size_t len,
                         const char *word_name, struct shakti_diag_buf *out);

int shakti_cat_find_atom(const char *data, size_t len,
                         const char *atom_name, struct shakti_diag_buf *out);

int shakti_cat_format_summary(const struct shakti_cat_summary *sum,
                              struct shakti_diag_buf *out);

#endif /* SHAKTI_KCT_CATALOG_VIEW_H */
