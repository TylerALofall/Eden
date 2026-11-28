/*
 * tests/test_shakti_heartbeat.c
 * Adversarial host C99 tests for Shakti 1:64:32 Sensory Convergence Gate.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "shakti_heartbeat.h"

static int g_run = 0;
static int g_failed = 0;

static void check(int cond, const char *name)
{
    g_run++;
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", name);
        g_failed++;
    }
}

int main(void)
{
    struct shakti_heartbeat hb;
    struct shakti_convergence_frame frame;
    struct shakti_packet out_pkts[16];
    uint8_t msg1[4] = { 'E', 'D', 'E', 'N' };
    uint8_t msg2[3] = { 1U, 64U, 32U };
    size_t i;

    shakti_hb_init(&hb);
    check(hb.beat == 0ULL, "init beat is 0");
    check(hb.text_pace_cps == SHAKTI_TEXT_PACE_DEFAULT, "init text pace 64 cps");

    /* Text pace bounds: 32..128 */
    check(shakti_hb_set_text_pace(&hb, 31U) == SHAKTI_HB_ERR_PACE, "reject pace < 32");
    check(shakti_hb_set_text_pace(&hb, 129U) == SHAKTI_HB_ERR_PACE, "reject pace > 128");
    check(shakti_hb_set_text_pace(&hb, 32U) == SHAKTI_HB_OK && hb.text_pace_cps == 32U, "accept pace 32");
    check(shakti_hb_set_text_pace(&hb, 128U) == SHAKTI_HB_OK && hb.text_pace_cps == 128U, "accept pace 128");

    /* Reject stale (beat <= current 0), bad lane, oversize payload, null */
    check(shakti_hb_prepare_packet(&hb, 0ULL, 1U, SHAKTI_LANE_HEARING, msg1, 4U) == SHAKTI_HB_ERR_STALE, "reject stale target beat 0");
    check(shakti_hb_prepare_packet(&hb, 1ULL, 1U, 8U, msg1, 4U) == SHAKTI_HB_ERR_LANE, "reject invalid lane 8");
    check(shakti_hb_prepare_packet(&hb, 1ULL, 1U, SHAKTI_LANE_DOC, msg1, SHAKTI_PKT_PAYLOAD_MAX + 1U) == SHAKTI_HB_ERR_LEN, "reject oversize payload");
    check(shakti_hb_prepare_packet(NULL, 1ULL, 1U, SHAKTI_LANE_DOC, msg1, 4U) == SHAKTI_HB_ERR_NULL, "reject null hb");

    /* Prepare ahead for beat 1 (Lanes 3 & 7) and beat 2 (Lane 2) */
    check(shakti_hb_prepare_packet(&hb, 1ULL, 101U, SHAKTI_LANE_HEARING, msg1, 4U) == SHAKTI_HB_OK, "queue hearing pkt for beat 1");
    check(shakti_hb_prepare_packet(&hb, 1ULL, 102U, SHAKTI_LANE_PAGE, msg2, 3U) == SHAKTI_HB_OK, "queue page pkt for beat 1");
    check(shakti_hb_prepare_packet(&hb, 2ULL, 103U, SHAKTI_LANE_VIDEO, msg1, 4U) == SHAKTI_HB_OK, "queue video pkt for beat 2");

    /* Beat 1: releases 2 packets, holds 1 future packet, enforces 1:64:32 */
    check(shakti_hb_tick_converge(&hb, &frame, out_pkts, 16U) == SHAKTI_HB_OK, "beat 1 converge ok");
    check(frame.beat == 1ULL, "beat 1 number");
    check(frame.audio_slots_due == 64U && frame.video_slots_due == 32U, "beat 1 ratio 1:64:32");
    check(frame.released_count == 2U, "beat 1 released 2");
    check(frame.held_future_count == 1U, "beat 1 held 1 future");
    check(frame.lane_mask == (uint8_t)((1U << SHAKTI_LANE_HEARING) | (1U << SHAKTI_LANE_PAGE)), "beat 1 lane mask exact");
    check(out_pkts[0].source_id == 101U && out_pkts[0].payload[0] == 'E', "beat 1 pkt0 intact");

    /* Beat 2: releases held video packet; beat never blocks even when queue empties */
    check(shakti_hb_tick_converge(&hb, &frame, out_pkts, 16U) == SHAKTI_HB_OK, "beat 2 converge ok");
    check(frame.beat == 2ULL && frame.released_count == 1U && frame.held_future_count == 0U, "beat 2 released future pkt");
    check(frame.lane_mask == (uint8_t)(1U << SHAKTI_LANE_VIDEO), "beat 2 lane mask video");

    /* Beat 3 with empty queue: heartbeat still advances (never stalls) */
    check(shakti_hb_tick_converge(&hb, &frame, out_pkts, 16U) == SHAKTI_HB_OK, "beat 3 empty converge ok");
    check(frame.beat == 3ULL && frame.released_count == 0U, "beat 3 advanced without blocking");
    check(hb.total_audio_slices == 192ULL && hb.total_video_frames == 96ULL, "cumulative 1:64:32 exact after 3 beats");

    /* Saturation test: fill all 128 slots, 129th must fail visibly with FULL */
    for (i = 0U; i < SHAKTI_PKT_QUEUE_CAP; i++) {
        check(shakti_hb_prepare_packet(&hb, 10ULL, (uint32_t)i, (uint8_t)(i & 7U), msg2, 3U) == SHAKTI_HB_OK, "fill queue slot");
    }
    check(shakti_hb_prepare_packet(&hb, 10ULL, 999U, SHAKTI_LANE_DOC, msg2, 3U) == SHAKTI_HB_ERR_FULL, "reject 129th pkt visibly");
    check(hb.total_queue_full == 1ULL, "queue full counter incremented");

    printf("TEST_SHAKTI_HEARTBEAT: run=%d failed=%d status=%s\n",
           g_run, g_failed, (g_failed == 0) ? "PASS" : "FAIL");
    return (g_failed == 0) ? 0 : 1;
}
