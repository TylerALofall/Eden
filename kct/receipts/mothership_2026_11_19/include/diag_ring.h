#ifndef SHAKTI_DIAG_RING_H
#define SHAKTI_DIAG_RING_H

#include <stddef.h>
#include <stdint.h>
#include "diag_fmt.h"

/*
 * Milestone 2 Task 1 (M2-T1):
 * Fixed-capacity, zero-heap diagnostic ring buffer and plain-text,
 * screen-reader-friendly status formatter.
 */

#define SHAKTI_DIAG_RING_SLOTS      32U
#define SHAKTI_DIAG_RECORD_MSG_CAP  96U

#define SHAKTI_DIAG_LVL_INFO   1U
#define SHAKTI_DIAG_LVL_WARN   2U
#define SHAKTI_DIAG_LVL_ERROR  3U
#define SHAKTI_DIAG_LVL_PANIC  4U

struct shakti_diag_record {
    uint64_t seq;
    uint64_t logical_tick;
    uint32_t level;
    uint8_t  truncated;
    uint8_t  reserved[3];
    char     msg[SHAKTI_DIAG_RECORD_MSG_CAP];
};

struct shakti_diag_ring {
    struct shakti_diag_record slots[SHAKTI_DIAG_RING_SLOTS];
    size_t   head;              /* Index of oldest live record */
    size_t   count;             /* Number of live records (0..SHAKTI_DIAG_RING_SLOTS) */
    uint64_t next_seq;          /* Next monotonic 1-based sequence number */
    uint64_t total_pushed;      /* Total accepted records since init */
    uint64_t overwritten_count; /* Number of oldest records overwritten when full */
    uint64_t rejected_count;    /* Number of invalid push attempts rejected */
};

/* Initializes ring to empty state. Returns 1 on success, 0 if ring is NULL. */
int shakti_diag_ring_init(struct shakti_diag_ring *ring);

/*
 * Appends a bounded diagnostic record to the ring.
 * - Rejects NULL ring, NULL/empty msg, or invalid level (outside 1..4).
 * - Scans msg up to SHAKTI_DIAG_RECORD_MSG_CAP - 1 bytes (safe on unterminated strings).
 * - If full, overwrites oldest slot and increments overwritten_count.
 * Returns 1 on accept, 0 on rejection.
 */
int shakti_diag_ring_push(
    struct shakti_diag_ring *ring,
    uint32_t level,
    uint64_t logical_tick,
    const char *msg
);

/*
 * Copies the `index`-th oldest live record (0 <= index < ring->count) into `out`.
 * Returns 1 on success, 0 if arguments are invalid or index >= ring->count.
 */
int shakti_diag_ring_get(
    const struct shakti_diag_ring *ring,
    size_t index,
    struct shakti_diag_record *out
);

/*
 * Formats a single-line, screen-reader-friendly ring status summary into `out`:
 *   "DIAG_RING: cap=32 used=<N> total=<T> overwritten=<O> rejected=<R> next_seq=<S>\r\n"
 * Returns 1 if formatted without truncation, 0 otherwise.
 */
int shakti_diag_ring_format_status(
    const struct shakti_diag_ring *ring,
    struct shakti_diag_buf *out
);

/*
 * Formats a single diagnostic record into `out`:
 *   "DIAG: seq=<S> tick=<T> level=<LVL> msg=<MSG>\r\n"
 * Returns 1 if formatted without truncation, 0 otherwise.
 */
int shakti_diag_ring_format_record(
    const struct shakti_diag_record *rec,
    struct shakti_diag_buf *out
);

#endif /* SHAKTI_DIAG_RING_H */
