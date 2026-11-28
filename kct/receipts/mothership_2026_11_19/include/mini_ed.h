/*
 * include/mini_ed.h
 *
 * Milestone 4 Task 2 (M4-T2): Accessible, line-oriented, zero-heap mini editor
 * buffer for Shakti OS. Plain-text, 7-bit clean ASCII, screen-reader-friendly.
 *
 * Invariants:
 * - Fixed capacity (64 lines x 128 bytes/line), zero dynamic allocation.
 * - Rejects non-ASCII (>127) and control chars (except tab) so source files
 *   written inside Shakti OS stay 7-bit clean for the KCT/m2 compiler gate.
 * - Explicit status codes on every operation; never silently truncates.
 */

#ifndef SHAKTI_MINI_ED_H
#define SHAKTI_MINI_ED_H

#include <stdint.h>
#include <stddef.h>
#include "diag_fmt.h"

#define SHAKTI_ED_MAX_LINES     64U
#define SHAKTI_ED_LINE_CAP      128U

#define SHAKTI_ED_OK            0
#define SHAKTI_ED_ERR_NULL      (-1)
#define SHAKTI_ED_ERR_FULL      (-2)
#define SHAKTI_ED_ERR_RANGE     (-3)
#define SHAKTI_ED_ERR_TOOLONG   (-4)
#define SHAKTI_ED_ERR_NONASCII  (-5)
#define SHAKTI_ED_ERR_BUF       (-6)

struct shakti_mini_ed {
    uint32_t line_count;
    uint32_t cursor_line; /* 1-indexed when line_count > 0, else 0 */
    uint32_t dirty;
    char     lines[SHAKTI_ED_MAX_LINES][SHAKTI_ED_LINE_CAP];
};

void shakti_ed_init(struct shakti_mini_ed *ed);
int  shakti_ed_append(struct shakti_mini_ed *ed, const char *text);
int  shakti_ed_replace(struct shakti_mini_ed *ed, uint32_t line_no_1based, const char *text);
int  shakti_ed_delete(struct shakti_mini_ed *ed, uint32_t line_no_1based);
int  shakti_ed_format_list(const struct shakti_mini_ed *ed, struct shakti_diag_buf *out);
int  shakti_ed_export_text(const struct shakti_mini_ed *ed, char *out_buf, size_t out_cap, size_t *out_len);

#endif /* SHAKTI_MINI_ED_H */
