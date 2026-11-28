#ifndef SHAKTI_TICK_CLOCK_H
#define SHAKTI_TICK_CLOCK_H

#include <stddef.h>
#include <stdint.h>
#include "diag_fmt.h"

/*
 * Milestone 2 Task 3 (M2-T3):
 * Separated external epoch timestamp vs. Shakti logical tick/frame clock
 * and bounded external event replay log.
 *
 * Design rules:
 * - Never depends on hosted <time.h> or busy-waits for wall-clock rollover.
 * - `logical_seq` is strictly monotonic (1-based) and independent of wall clock.
 * - External epoch regression (e.g. NTP/RTC step back) is clamped and counted.
 * - Frame saturation returns an explicit error instead of hanging.
 */

#define SHAKTI_TICK_FRAME_LIMIT 1000U
#define SHAKTI_EVENT_LOG_CAP    64U

/* Event kinds for deterministic replay */
#define SHAKTI_EVT_BOOT_HANDOFF 1U
#define SHAKTI_EVT_SERIAL_INIT  2U
#define SHAKTI_EVT_MEM_MAP      3U
#define SHAKTI_EVT_MEM_OWNER    4U
#define SHAKTI_EVT_INPUT_BYTE   5U
#define SHAKTI_EVT_TIMER_PULSE  6U

/* Explicit status codes */
#define SHAKTI_TICK_OK                  0
#define SHAKTI_TICK_ERR_NULL            1
#define SHAKTI_TICK_ERR_SEQ_OVERFLOW    2
#define SHAKTI_TICK_ERR_FRAME_SATURATED 3
#define SHAKTI_TICK_ERR_BAD_EVENT       4
#define SHAKTI_TICK_ERR_LOG_FULL        5

struct shakti_tick {
    uint64_t logical_seq;
    int64_t  epoch_sec;
    uint32_t frame;
    uint8_t  has_epoch;
    uint8_t  reserved[3];
};

struct shakti_tick_clock {
    uint64_t next_logical_seq;
    int64_t  last_epoch_sec;
    uint32_t next_frame;
    uint8_t  has_epoch;
    uint8_t  reserved[3];
    uint64_t clock_regressions;
    uint64_t frame_saturations;
};

struct shakti_event_record {
    struct shakti_tick tick;
    uint32_t event_kind;
    uint32_t reserved;
    uint64_t payload_u64;
};

struct shakti_event_log {
    struct shakti_event_record entries[SHAKTI_EVENT_LOG_CAP];
    size_t   count;
    uint64_t dropped_events;
};

/* Initializes clock to logical_seq=1, epoch=0, frame=0. Returns 1 on success, 0 on NULL. */
int shakti_tick_clock_init(struct shakti_tick_clock *clk);

/* Initializes replay event log to empty. Returns 1 on success, 0 on NULL. */
int shakti_event_log_init(struct shakti_event_log *log);

/*
 * Advances the logical clock and binds an optional external epoch second.
 * Returns SHAKTI_TICK_OK (0) on success, or SHAKTI_TICK_ERR_* on saturation/overflow.
 */
int shakti_tick_next(
    struct shakti_tick_clock *clk,
    int64_t ext_epoch_sec,
    int has_ext_epoch,
    struct shakti_tick *out_tick
);

/*
 * Records an external event with its bound tick into the fixed-capacity replay log.
 * Refuses to overwrite existing replay entries when full (returns SHAKTI_TICK_ERR_LOG_FULL).
 */
int shakti_event_log_record(
    struct shakti_event_log *log,
    const struct shakti_tick *tick,
    uint32_t event_kind,
    uint64_t payload_u64
);

/* By-copy retrieval of recorded event at `index`. Returns 1 on success, 0 otherwise. */
int shakti_event_log_get(
    const struct shakti_event_log *log,
    size_t index,
    struct shakti_event_record *out
);

/* Formats plain-text status summary into `out`. Returns 1 if fit without truncation, 0 otherwise. */
int shakti_tick_format_status(
    const struct shakti_tick_clock *clk,
    const struct shakti_event_log *log,
    struct shakti_diag_buf *out
);

#endif /* SHAKTI_TICK_CLOCK_H */
