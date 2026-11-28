#ifndef SHAKTI_DIAG_FMT_H
#define SHAKTI_DIAG_FMT_H

#include <stddef.h>
#include <stdint.h>

/*
 * Bounded, fixed-capacity diagnostic buffer and formatter.
 *
 * Ownership & safety contract:
 * - No dynamic allocation (no malloc/heap).
 * - Caller owns the backing char array and initializes shakti_diag_buf.
 * - Buffer is ALWAYS NUL-terminated when cap > 0.
 * - Any write that cannot fit completely sets truncated = 1, writes as many
 *   bytes as fit before the NUL terminator, and increments dropped_bytes by
 *   the exact count of unstored payload bytes.
 * - Invalid arguments (NULL struct, NULL backing buffer, or cap == 0) leave
 *   state safe and return 0 (visible failure).
 */
struct shakti_diag_buf {
    char   *data;
    size_t  cap;
    size_t  len;
    size_t  dropped_bytes;
    int     truncated;
};

/* Returns 1 on success, 0 if buf or backing is NULL or cap == 0. */
int shakti_diag_init(struct shakti_diag_buf *buf, char *backing, size_t cap);

/* Appends a single byte. Returns 1 if stored, 0 if truncated or invalid. */
int shakti_diag_putc(struct shakti_diag_buf *buf, char c);

/*
 * Appends a NUL-terminated string bounded by max_chars.
 * If s is NULL, appends the literal "(null)" (subject to capacity).
 * If s does not contain a NUL within max_chars, stops at max_chars and marks
 * truncated = 1 so an unterminated string can never hang the kernel.
 * Returns 1 if all intended characters fit without truncation, 0 otherwise.
 */
int shakti_diag_puts_bounded(struct shakti_diag_buf *buf, const char *s, size_t max_chars);

/* Appends unsigned 64-bit decimal. Returns 1 if all digits fit, 0 otherwise. */
int shakti_diag_put_u64(struct shakti_diag_buf *buf, uint64_t val);

/* Appends signed 64-bit decimal (safe for INT64_MIN). Returns 1 if fit, 0 otherwise. */
int shakti_diag_put_i64(struct shakti_diag_buf *buf, int64_t val);

/* Appends 0x-prefixed 16-digit uppercase hex. Returns 1 if all 18 chars fit, 0 otherwise. */
int shakti_diag_put_hex64(struct shakti_diag_buf *buf, uint64_t val);

/*
 * Formats a structured, single-line screen-reader-friendly panic record into
 * a caller-owned buffer:
 *   "PANIC: file=<file> line=<line> code=<hex> reason=<reason>\r\n"
 * If truncation occurs and cap >= 8, overwrites the final 6 characters before
 * NUL with " [TRUNC]\r\n" (or "!\r\n" for tiny buffers) so screen readers and
 * automated parsers visibly detect truncation.
 * Returns 1 if complete record fit without truncation, 0 if truncated/invalid.
 */
int shakti_diag_format_panic(
    struct shakti_diag_buf *buf,
    const char *file,
    uint32_t line,
    uint64_t code,
    const char *reason
);

#endif /* SHAKTI_DIAG_FMT_H */
