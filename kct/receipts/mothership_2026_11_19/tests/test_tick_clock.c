#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "tick_clock.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define CHECK(cond, msg) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg)); \
    } \
} while (0)

static void test_null_and_logical_only_ticks(void)
{
    struct shakti_tick_clock clk;
    struct shakti_tick t1, t2;

    CHECK(shakti_tick_clock_init(NULL) == 0, "NULL clock init rejected");
    CHECK(shakti_event_log_init(NULL) == 0, "NULL event log init rejected");
    CHECK(shakti_tick_next(NULL, 0, 0, &t1) == SHAKTI_TICK_ERR_NULL, "NULL clk rejected");
    CHECK(shakti_tick_clock_init(&clk) == 1, "init clock OK");
    CHECK(shakti_tick_next(&clk, 0, 0, NULL) == SHAKTI_TICK_ERR_NULL, "NULL out_tick rejected");

    /* Pure logical ticks without external epoch */
    CHECK(shakti_tick_next(&clk, 0, 0, &t1) == SHAKTI_TICK_OK, "logical tick 1 OK");
    CHECK(shakti_tick_next(&clk, 0, 0, &t2) == SHAKTI_TICK_OK, "logical tick 2 OK");
    CHECK(t1.logical_seq == 1ULL && t1.frame == 0U && t1.has_epoch == 0U, "tick 1 state");
    CHECK(t2.logical_seq == 2ULL && t2.frame == 1U && t2.has_epoch == 0U, "tick 2 state");
}

static void test_epoch_advance_and_regression_clamping(void)
{
    struct shakti_tick_clock clk;
    struct shakti_tick t;

    CHECK(shakti_tick_clock_init(&clk) == 1, "init clock");
    CHECK(shakti_tick_next(&clk, 1700000000LL, 1, &t) == SHAKTI_TICK_OK, "epoch 1700000000 tick");
    CHECK(t.epoch_sec == 1700000000LL && t.frame == 0U && t.has_epoch == 1U, "epoch bound");

    CHECK(shakti_tick_next(&clk, 1700000000LL, 1, &t) == SHAKTI_TICK_OK, "same epoch increments frame");
    CHECK(t.frame == 1U && t.logical_seq == 2ULL, "frame=1 seq=2");

    /* External clock steps backwards by 500s -> must clamp to 1700000000 and count regression */
    CHECK(shakti_tick_next(&clk, 1699999500LL, 1, &t) == SHAKTI_TICK_OK, "regression clamped");
    CHECK(t.epoch_sec == 1700000000LL && t.frame == 2U && clk.clock_regressions == 1ULL,
          "epoch clamped and regression counted");

    /* External clock advances -> resets frame to 0 */
    CHECK(shakti_tick_next(&clk, 1700000001LL, 1, &t) == SHAKTI_TICK_OK, "epoch advance");
    CHECK(t.epoch_sec == 1700000001LL && t.frame == 0U && t.logical_seq == 4ULL,
          "frame reset to 0 on epoch advance");
}

static void test_frame_saturation_and_seq_overflow(void)
{
    struct shakti_tick_clock clk;
    struct shakti_tick t;
    uint32_t i;

    CHECK(shakti_tick_clock_init(&clk) == 1, "init clock");

    /* Saturate frame counter without advancing epoch */
    for (i = 0U; i < SHAKTI_TICK_FRAME_LIMIT; i++) {
        CHECK(shakti_tick_next(&clk, 100LL, 1, &t) == SHAKTI_TICK_OK, "tick before limit");
    }
    CHECK(shakti_tick_next(&clk, 100LL, 1, &t) == SHAKTI_TICK_ERR_FRAME_SATURATED,
          "1001st tick in same epoch returns ERR_FRAME_SATURATED without hanging");
    CHECK(clk.frame_saturations == 1ULL, "saturation counted");

    /* Advancing epoch clears saturation */
    CHECK(shakti_tick_next(&clk, 101LL, 1, &t) == SHAKTI_TICK_OK, "new epoch recovers");
    CHECK(t.frame == 0U && t.logical_seq == (uint64_t)SHAKTI_TICK_FRAME_LIMIT + 1ULL,
          "logical_seq stayed monotonic across saturation");

    /* Force UINT64_MAX sequence overflow check */
    clk.next_logical_seq = UINT64_MAX;
    CHECK(shakti_tick_next(&clk, 102LL, 1, &t) == SHAKTI_TICK_ERR_SEQ_OVERFLOW,
          "UINT64_MAX sequence overflow rejected visibly");
}

static void test_replay_log_bounds_and_status_format(void)
{
    struct shakti_tick_clock clk;
    struct shakti_event_log log;
    struct shakti_tick t;
    struct shakti_event_record rec;
    struct shakti_diag_buf buf;
    char backing[160];
    uint32_t i;

    CHECK(shakti_tick_clock_init(&clk) == 1, "init clock");
    CHECK(shakti_event_log_init(&log) == 1, "init event log");

    /* Invalid event rejection */
    t.logical_seq = 0ULL;
    CHECK(shakti_event_log_record(&log, &t, SHAKTI_EVT_BOOT_HANDOFF, 0ULL) == SHAKTI_TICK_ERR_BAD_EVENT,
          "seq=0 tick rejected");
    CHECK(shakti_tick_next(&clk, 500LL, 1, &t) == SHAKTI_TICK_OK, "tick 1");
    CHECK(shakti_event_log_record(&log, &t, 999U, 0ULL) == SHAKTI_TICK_ERR_BAD_EVENT,
          "invalid event_kind rejected");
    CHECK(log.dropped_events == 2ULL, "2 bad events counted in dropped_events");

    /* Fill all 64 slots */
    for (i = 0U; i < SHAKTI_EVENT_LOG_CAP; i++) {
        CHECK(shakti_tick_next(&clk, 500LL, 1, &t) == SHAKTI_TICK_OK, "tick for log");
        CHECK(shakti_event_log_record(&log, &t, SHAKTI_EVT_INPUT_BYTE, (uint64_t)i) == SHAKTI_TICK_OK,
              "record valid event");
    }

    /* 65th event must fail visibly with ERR_LOG_FULL */
    CHECK(shakti_tick_next(&clk, 500LL, 1, &t) == SHAKTI_TICK_OK, "tick 66");
    CHECK(shakti_event_log_record(&log, &t, SHAKTI_EVT_INPUT_BYTE, 64ULL) == SHAKTI_TICK_ERR_LOG_FULL,
          "65th event rejected with ERR_LOG_FULL");
    CHECK(log.count == SHAKTI_EVENT_LOG_CAP && log.dropped_events == 3ULL,
          "count=64 and dropped=3");

    CHECK(shakti_event_log_get(&log, 0U, &rec) == 1 && rec.payload_u64 == 0ULL, "oldest event preserved");
    CHECK(shakti_event_log_get(&log, 63U, &rec) == 1 && rec.payload_u64 == 63ULL, "64th event preserved");
    CHECK(shakti_event_log_get(&log, 64U, &rec) == 0, "out-of-bounds get rejected");

    CHECK(shakti_diag_init(&buf, backing, sizeof(backing)) == 1, "init status buf");
    CHECK(shakti_tick_format_status(&clk, &log, &buf) == 1, "format status fits");
    CHECK(strcmp(buf.data,
          "TICK_CLOCK: seq=66 epoch=500 frame=66 reg=0 sat=0 events=64/64 dropped=3\r\n") == 0,
          "exact plain-text TICK_CLOCK status line");
}

int main(void)
{
    test_null_and_logical_only_ticks();
    test_epoch_advance_and_regression_clamping();
    test_frame_saturation_and_seq_overflow();
    test_replay_log_bounds_and_status_format();

    printf("TEST_TICK_CLOCK: run=%d failed=%d status=%s\n",
           g_tests_run, g_tests_failed, (g_tests_failed == 0) ? "PASS" : "FAIL");
    return (g_tests_failed == 0) ? 0 : 1;
}
