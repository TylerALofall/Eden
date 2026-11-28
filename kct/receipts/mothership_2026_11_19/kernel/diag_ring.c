#include "diag_ring.h"

static void zero_record(struct shakti_diag_record *rec)
{
    size_t i;
    rec->seq = 0ULL;
    rec->logical_tick = 0ULL;
    rec->level = 0U;
    rec->truncated = 0U;
    rec->reserved[0] = 0U;
    rec->reserved[1] = 0U;
    rec->reserved[2] = 0U;
    for (i = 0U; i < SHAKTI_DIAG_RECORD_MSG_CAP; i++) {
        rec->msg[i] = '\0';
    }
}

static const char *level_name(uint32_t level)
{
    switch (level) {
        case SHAKTI_DIAG_LVL_INFO:  return "INFO";
        case SHAKTI_DIAG_LVL_WARN:  return "WARN";
        case SHAKTI_DIAG_LVL_ERROR: return "ERROR";
        case SHAKTI_DIAG_LVL_PANIC: return "PANIC";
        default:                    return "UNKNOWN";
    }
}

int shakti_diag_ring_init(struct shakti_diag_ring *ring)
{
    size_t i;
    if (ring == NULL) {
        return 0;
    }
    ring->head = 0U;
    ring->count = 0U;
    ring->next_seq = 1ULL;
    ring->total_pushed = 0ULL;
    ring->overwritten_count = 0ULL;
    ring->rejected_count = 0ULL;
    for (i = 0U; i < SHAKTI_DIAG_RING_SLOTS; i++) {
        zero_record(&ring->slots[i]);
    }
    return 1;
}

int shakti_diag_ring_push(
    struct shakti_diag_ring *ring,
    uint32_t level,
    uint64_t logical_tick,
    const char *msg
)
{
    size_t write_idx;
    size_t i;
    struct shakti_diag_record *slot;

    if (ring == NULL) {
        return 0;
    }
    if (ring->head >= SHAKTI_DIAG_RING_SLOTS || ring->count > SHAKTI_DIAG_RING_SLOTS) {
        ring->rejected_count++;
        return 0;
    }
    if (msg == NULL || msg[0] == '\0' ||
        level < SHAKTI_DIAG_LVL_INFO || level > SHAKTI_DIAG_LVL_PANIC) {
        ring->rejected_count++;
        return 0;
    }

    if (ring->count < SHAKTI_DIAG_RING_SLOTS) {
        write_idx = (ring->head + ring->count) % SHAKTI_DIAG_RING_SLOTS;
        ring->count++;
    } else {
        /* Ring is full: overwrite oldest slot at head and advance head */
        write_idx = ring->head;
        ring->head = (ring->head + 1U) % SHAKTI_DIAG_RING_SLOTS;
        ring->overwritten_count++;
    }

    slot = &ring->slots[write_idx];
    zero_record(slot);
    slot->seq = ring->next_seq;
    ring->next_seq++;
    ring->total_pushed++;
    slot->logical_tick = logical_tick;
    slot->level = level;

    for (i = 0U; i < SHAKTI_DIAG_RECORD_MSG_CAP - 1U; i++) {
        if (msg[i] == '\0') {
            break;
        }
        slot->msg[i] = msg[i];
    }
    slot->msg[i] = '\0';

    /* Mark truncated if input did not terminate within SHAKTI_DIAG_RECORD_MSG_CAP - 1 */
    if (i == (SHAKTI_DIAG_RECORD_MSG_CAP - 1U) && msg[i] != '\0') {
        slot->truncated = 1U;
    }

    return 1;
}

int shakti_diag_ring_get(
    const struct shakti_diag_ring *ring,
    size_t index,
    struct shakti_diag_record *out
)
{
    size_t slot_idx;
    size_t i;

    if (ring == NULL || out == NULL) {
        return 0;
    }
    if (ring->head >= SHAKTI_DIAG_RING_SLOTS || ring->count > SHAKTI_DIAG_RING_SLOTS) {
        return 0;
    }
    if (index >= ring->count) {
        return 0;
    }

    slot_idx = (ring->head + index) % SHAKTI_DIAG_RING_SLOTS;
    out->seq = ring->slots[slot_idx].seq;
    out->logical_tick = ring->slots[slot_idx].logical_tick;
    out->level = ring->slots[slot_idx].level;
    out->truncated = ring->slots[slot_idx].truncated;
    out->reserved[0] = 0U;
    out->reserved[1] = 0U;
    out->reserved[2] = 0U;
    for (i = 0U; i < SHAKTI_DIAG_RECORD_MSG_CAP; i++) {
        out->msg[i] = ring->slots[slot_idx].msg[i];
    }
    out->msg[SHAKTI_DIAG_RECORD_MSG_CAP - 1U] = '\0';
    return 1;
}

int shakti_diag_ring_format_status(
    const struct shakti_diag_ring *ring,
    struct shakti_diag_buf *out
)
{
    int ok = 1;
    if (ring == NULL || out == NULL) {
        return 0;
    }

    if (!shakti_diag_puts_bounded(out, "DIAG_RING: cap=", 15U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)SHAKTI_DIAG_RING_SLOTS)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " used=", 6U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)ring->count)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " total=", 7U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, ring->total_pushed)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " overwritten=", 13U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, ring->overwritten_count)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " rejected=", 10U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, ring->rejected_count)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " next_seq=", 10U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, ring->next_seq)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }

    return (ok && !out->truncated) ? 1 : 0;
}

int shakti_diag_ring_format_record(
    const struct shakti_diag_record *rec,
    struct shakti_diag_buf *out
)
{
    int ok = 1;
    if (rec == NULL || out == NULL) {
        return 0;
    }

    if (!shakti_diag_puts_bounded(out, "DIAG: seq=", 10U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, rec->seq)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " tick=", 6U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, rec->logical_tick)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " level=", 7U)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, level_name(rec->level), 16U)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " msg=", 5U)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, rec->msg, SHAKTI_DIAG_RECORD_MSG_CAP)) { ok = 0; }
    if (rec->truncated) {
        if (!shakti_diag_puts_bounded(out, " [TRUNC]", 8U)) { ok = 0; }
    }
    if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }

    return (ok && !out->truncated) ? 1 : 0;
}
