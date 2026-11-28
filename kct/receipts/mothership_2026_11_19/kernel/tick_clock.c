#include "tick_clock.h"

int shakti_tick_clock_init(struct shakti_tick_clock *clk)
{
    if (clk == NULL) {
        return 0;
    }
    clk->next_logical_seq = 1ULL;
    clk->last_epoch_sec = 0;
    clk->next_frame = 0U;
    clk->has_epoch = 0U;
    clk->reserved[0] = 0U;
    clk->reserved[1] = 0U;
    clk->reserved[2] = 0U;
    clk->clock_regressions = 0ULL;
    clk->frame_saturations = 0ULL;
    return 1;
}

int shakti_event_log_init(struct shakti_event_log *log)
{
    size_t i;
    if (log == NULL) {
        return 0;
    }
    log->count = 0U;
    log->dropped_events = 0ULL;
    for (i = 0U; i < SHAKTI_EVENT_LOG_CAP; i++) {
        log->entries[i].tick.logical_seq = 0ULL;
        log->entries[i].tick.epoch_sec = 0;
        log->entries[i].tick.frame = 0U;
        log->entries[i].tick.has_epoch = 0U;
        log->entries[i].tick.reserved[0] = 0U;
        log->entries[i].tick.reserved[1] = 0U;
        log->entries[i].tick.reserved[2] = 0U;
        log->entries[i].event_kind = 0U;
        log->entries[i].reserved = 0U;
        log->entries[i].payload_u64 = 0ULL;
    }
    return 1;
}

int shakti_tick_next(
    struct shakti_tick_clock *clk,
    int64_t ext_epoch_sec,
    int has_ext_epoch,
    struct shakti_tick *out_tick
)
{
    if (clk == NULL || out_tick == NULL) {
        return SHAKTI_TICK_ERR_NULL;
    }

    if (clk->next_logical_seq == UINT64_MAX) {
        return SHAKTI_TICK_ERR_SEQ_OVERFLOW;
    }

    if (has_ext_epoch) {
        if (!clk->has_epoch) {
            clk->last_epoch_sec = ext_epoch_sec;
            clk->next_frame = 0U;
            clk->has_epoch = 1U;
        } else if (ext_epoch_sec > clk->last_epoch_sec) {
            clk->last_epoch_sec = ext_epoch_sec;
            clk->next_frame = 0U;
        } else if (ext_epoch_sec < clk->last_epoch_sec) {
            /* Clamp backwards wall-clock jump to last_epoch_sec */
            clk->clock_regressions++;
        }
    }

    if (clk->next_frame >= SHAKTI_TICK_FRAME_LIMIT) {
        clk->frame_saturations++;
        return SHAKTI_TICK_ERR_FRAME_SATURATED;
    }

    out_tick->logical_seq = clk->next_logical_seq;
    out_tick->epoch_sec = clk->last_epoch_sec;
    out_tick->frame = clk->next_frame;
    out_tick->has_epoch = clk->has_epoch;
    out_tick->reserved[0] = 0U;
    out_tick->reserved[1] = 0U;
    out_tick->reserved[2] = 0U;

    clk->next_logical_seq++;
    clk->next_frame++;
    return SHAKTI_TICK_OK;
}

int shakti_event_log_record(
    struct shakti_event_log *log,
    const struct shakti_tick *tick,
    uint32_t event_kind,
    uint64_t payload_u64
)
{
    struct shakti_event_record *dst;

    if (log == NULL) {
        return SHAKTI_TICK_ERR_NULL;
    }
    if (tick == NULL || tick->logical_seq == 0ULL ||
        event_kind < SHAKTI_EVT_BOOT_HANDOFF || event_kind > SHAKTI_EVT_TIMER_PULSE) {
        log->dropped_events++;
        return SHAKTI_TICK_ERR_BAD_EVENT;
    }
    if (log->count >= SHAKTI_EVENT_LOG_CAP) {
        log->dropped_events++;
        return SHAKTI_TICK_ERR_LOG_FULL;
    }

    dst = &log->entries[log->count];
    dst->tick = *tick;
    dst->event_kind = event_kind;
    dst->reserved = 0U;
    dst->payload_u64 = payload_u64;
    log->count++;
    return SHAKTI_TICK_OK;
}

int shakti_event_log_get(
    const struct shakti_event_log *log,
    size_t index,
    struct shakti_event_record *out
)
{
    if (log == NULL || out == NULL || log->count > SHAKTI_EVENT_LOG_CAP) {
        return 0;
    }
    if (index >= log->count) {
        return 0;
    }
    *out = log->entries[index];
    return 1;
}

int shakti_tick_format_status(
    const struct shakti_tick_clock *clk,
    const struct shakti_event_log *log,
    struct shakti_diag_buf *out
)
{
    int ok = 1;
    uint64_t cur_seq;
    if (clk == NULL || log == NULL || out == NULL) {
        return 0;
    }
    cur_seq = (clk->next_logical_seq > 0ULL) ? (clk->next_logical_seq - 1ULL) : 0ULL;

    if (!shakti_diag_puts_bounded(out, "TICK_CLOCK: seq=", 16U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, cur_seq)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " epoch=", 7U)) { ok = 0; }
    if (!shakti_diag_put_i64(out, clk->last_epoch_sec)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " frame=", 7U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)clk->next_frame)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " reg=", 5U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, clk->clock_regressions)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " sat=", 5U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, clk->frame_saturations)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " events=", 8U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)log->count)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, "/", 1U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)SHAKTI_EVENT_LOG_CAP)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " dropped=", 9U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, log->dropped_events)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }

    return (ok && !out->truncated) ? 1 : 0;
}
