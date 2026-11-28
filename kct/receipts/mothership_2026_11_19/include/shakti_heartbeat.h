/*
 * include/shakti_heartbeat.h
 *
 * Shakti Sensory Convergence & 8-Lane Freeway Heartbeat Gate.
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 *
 * Invariants:
 * - Fixed sensory ratio per beat: 1 Heartbeat : 64 Audio slices : 32 Visual frames.
 * - Text recirculation pace (32..128 chars/sec) is decoupled from 1:64:32.
 * - "Gate holds packets, never the heartbeat": beat advancement never blocks.
 * - 8-Lane Manifest:
 *     Lanes 0..3 (1..4): pure sensory (Doc/CWL, 400-750nm Sight, 32 FPS Video, 64 Hz Hearing)
 *     Lanes 4..7 (5..8): shared with continuous reasoning loop (LT Library, ST Desk,
 *                        Curriculum/Training, Working Focus Page)
 */

#ifndef SHAKTI_HEARTBEAT_H
#define SHAKTI_HEARTBEAT_H

#include <stdint.h>
#include <stddef.h>

#define SHAKTI_RATIO_BEAT        1U
#define SHAKTI_RATIO_AUDIO       64U
#define SHAKTI_RATIO_VIDEO       32U

#define SHAKTI_TEXT_PACE_MIN     32U
#define SHAKTI_TEXT_PACE_DEFAULT 64U
#define SHAKTI_TEXT_PACE_MAX     128U

#define SHAKTI_LANE_COUNT        8U
#define SHAKTI_LANE_DOC          0U /* Lane 1: B&W Doc + CWL + Ctx */
#define SHAKTI_LANE_SIGHT        1U /* Lane 2: 400-750nm Sight */
#define SHAKTI_LANE_VIDEO        2U /* Lane 3: 32 FPS Video */
#define SHAKTI_LANE_HEARING      3U /* Lane 4: 64 Hz Hearing */
#define SHAKTI_LANE_LIBRARY      4U /* Lane 5: LT Capsules (Library) */
#define SHAKTI_LANE_DESK         5U /* Lane 6: ST Memory (Desk) */
#define SHAKTI_LANE_CURRICULUM   6U /* Lane 7: Curriculum / Training */
#define SHAKTI_LANE_PAGE         7U /* Lane 8: Working Focus (Page) */

#define SHAKTI_PKT_QUEUE_CAP     128U
#define SHAKTI_PKT_PAYLOAD_MAX   32U

#define SHAKTI_HB_OK             0
#define SHAKTI_HB_ERR_NULL       (-1)
#define SHAKTI_HB_ERR_LANE       (-2)
#define SHAKTI_HB_ERR_FULL       (-3)
#define SHAKTI_HB_ERR_STALE      (-4)
#define SHAKTI_HB_ERR_PACE       (-5)
#define SHAKTI_HB_ERR_LEN        (-6)

struct shakti_packet {
    uint64_t target_beat;
    uint32_t source_id;
    uint8_t  lane;
    uint8_t  payload_len;
    uint8_t  in_use;
    uint8_t  reserved;
    uint8_t  payload[SHAKTI_PKT_PAYLOAD_MAX];
};

struct shakti_convergence_frame {
    uint64_t beat;
    uint32_t audio_slots_due;
    uint32_t video_slots_due;
    uint32_t released_count;
    uint32_t held_future_count;
    uint32_t dropped_stale_count;
    uint8_t  lane_mask; /* bit i set if lane i delivered a packet this beat */
};

struct shakti_heartbeat {
    uint64_t beat;
    uint64_t total_audio_slices;
    uint64_t total_video_frames;
    uint64_t total_released;
    uint64_t total_dropped_stale;
    uint64_t total_queue_full;
    uint32_t text_pace_cps;
    struct shakti_packet queue[SHAKTI_PKT_QUEUE_CAP];
};

void shakti_hb_init(struct shakti_heartbeat *hb);
int  shakti_hb_set_text_pace(struct shakti_heartbeat *hb, uint32_t cps);
int  shakti_hb_prepare_packet(struct shakti_heartbeat *hb,
                              uint64_t target_beat,
                              uint32_t source_id,
                              uint8_t lane,
                              const uint8_t *payload,
                              size_t payload_len);
int  shakti_hb_tick_converge(struct shakti_heartbeat *hb,
                             struct shakti_convergence_frame *out_frame,
                             struct shakti_packet *out_pkts,
                             size_t out_pkts_cap);

#endif /* SHAKTI_HEARTBEAT_H */
