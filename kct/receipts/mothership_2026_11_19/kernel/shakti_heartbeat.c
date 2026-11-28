/*
 * kernel/shakti_heartbeat.c
 *
 * Shakti Sensory Convergence & 8-Lane Freeway Heartbeat Gate.
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 */

#include "shakti_heartbeat.h"

static void hb_zero_bytes(uint8_t *dst, size_t n)
{
    size_t i;
    for (i = 0U; i < n; i++) {
        dst[i] = 0U;
    }
}

static void hb_copy_bytes(uint8_t *dst, const uint8_t *src, size_t n)
{
    size_t i;
    for (i = 0U; i < n; i++) {
        dst[i] = src[i];
    }
}

void shakti_hb_init(struct shakti_heartbeat *hb)
{
    size_t i;
    if (hb == NULL) {
        return;
    }
    hb->beat = 0ULL;
    hb->total_audio_slices = 0ULL;
    hb->total_video_frames = 0ULL;
    hb->total_released = 0ULL;
    hb->total_dropped_stale = 0ULL;
    hb->total_queue_full = 0ULL;
    hb->text_pace_cps = SHAKTI_TEXT_PACE_DEFAULT;
    for (i = 0U; i < SHAKTI_PKT_QUEUE_CAP; i++) {
        hb->queue[i].target_beat = 0ULL;
        hb->queue[i].source_id = 0U;
        hb->queue[i].lane = 0U;
        hb->queue[i].payload_len = 0U;
        hb->queue[i].in_use = 0U;
        hb->queue[i].reserved = 0U;
        hb_zero_bytes(hb->queue[i].payload, SHAKTI_PKT_PAYLOAD_MAX);
    }
}

int shakti_hb_set_text_pace(struct shakti_heartbeat *hb, uint32_t cps)
{
    if (hb == NULL) {
        return SHAKTI_HB_ERR_NULL;
    }
    if (cps < SHAKTI_TEXT_PACE_MIN || cps > SHAKTI_TEXT_PACE_MAX) {
        return SHAKTI_HB_ERR_PACE;
    }
    hb->text_pace_cps = cps;
    return SHAKTI_HB_OK;
}

int shakti_hb_prepare_packet(struct shakti_heartbeat *hb,
                             uint64_t target_beat,
                             uint32_t source_id,
                             uint8_t lane,
                             const uint8_t *payload,
                             size_t payload_len)
{
    size_t i;
    if (hb == NULL) {
        return SHAKTI_HB_ERR_NULL;
    }
    if (lane >= SHAKTI_LANE_COUNT) {
        return SHAKTI_HB_ERR_LANE;
    }
    if (payload_len > SHAKTI_PKT_PAYLOAD_MAX) {
        return SHAKTI_HB_ERR_LEN;
    }
    if (payload_len > 0U && payload == NULL) {
        return SHAKTI_HB_ERR_NULL;
    }
    /* Reject packets already behind the current beat */
    if (target_beat <= hb->beat) {
        hb->total_dropped_stale++;
        return SHAKTI_HB_ERR_STALE;
    }
    for (i = 0U; i < SHAKTI_PKT_QUEUE_CAP; i++) {
        if (hb->queue[i].in_use == 0U) {
            hb->queue[i].target_beat = target_beat;
            hb->queue[i].source_id = source_id;
            hb->queue[i].lane = lane;
            hb->queue[i].payload_len = (uint8_t)payload_len;
            hb->queue[i].in_use = 1U;
            hb->queue[i].reserved = 0U;
            hb_zero_bytes(hb->queue[i].payload, SHAKTI_PKT_PAYLOAD_MAX);
            if (payload_len > 0U) {
                hb_copy_bytes(hb->queue[i].payload, payload, payload_len);
            }
            return SHAKTI_HB_OK;
        }
    }
    hb->total_queue_full++;
    return SHAKTI_HB_ERR_FULL;
}

int shakti_hb_tick_converge(struct shakti_heartbeat *hb,
                            struct shakti_convergence_frame *out_frame,
                            struct shakti_packet *out_pkts,
                            size_t out_pkts_cap)
{
    size_t i;
    uint32_t released = 0U;
    uint32_t held_future = 0U;
    uint32_t dropped_stale = 0U;
    uint8_t lane_mask = 0U;

    if (hb == NULL || out_frame == NULL) {
        return SHAKTI_HB_ERR_NULL;
    }

    /* Heartbeat NEVER blocks: advance beat and exact 1:64:32 counters first */
    hb->beat += SHAKTI_RATIO_BEAT;
    hb->total_audio_slices += SHAKTI_RATIO_AUDIO;
    hb->total_video_frames += SHAKTI_RATIO_VIDEO;

    for (i = 0U; i < SHAKTI_PKT_QUEUE_CAP; i++) {
        if (hb->queue[i].in_use == 0U) {
            continue;
        }
        if (hb->queue[i].target_beat == hb->beat) {
            lane_mask = (uint8_t)(lane_mask | (uint8_t)(1U << hb->queue[i].lane));
            if (out_pkts != NULL && (size_t)released < out_pkts_cap) {
                out_pkts[released] = hb->queue[i];
            }
            released++;
            hb->total_released++;
            hb->queue[i].in_use = 0U;
        } else if (hb->queue[i].target_beat < hb->beat) {
            dropped_stale++;
            hb->total_dropped_stale++;
            hb->queue[i].in_use = 0U;
        } else {
            held_future++;
        }
    }

    out_frame->beat = hb->beat;
    out_frame->audio_slots_due = SHAKTI_RATIO_AUDIO;
    out_frame->video_slots_due = SHAKTI_RATIO_VIDEO;
    out_frame->released_count = released;
    out_frame->held_future_count = held_future;
    out_frame->dropped_stale_count = dropped_stale;
    out_frame->lane_mask = lane_mask;
    return SHAKTI_HB_OK;
}
