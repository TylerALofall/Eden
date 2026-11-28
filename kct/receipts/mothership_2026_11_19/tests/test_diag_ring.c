#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "diag_ring.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define CHECK(cond, msg) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg)); \
    } \
} while (0)

static void test_init_and_invalid_push_guards(void)
{
    struct shakti_diag_ring ring;
    struct shakti_diag_record rec;

    CHECK(shakti_diag_ring_init(NULL) == 0, "init NULL ring rejected");
    CHECK(shakti_diag_ring_init(&ring) == 1, "init valid ring succeeds");
    CHECK(ring.count == 0U && ring.next_seq == 1ULL && ring.overwritten_count == 0ULL,
          "initial ring counters zeroed and next_seq=1");

    /* Invalid pushes */
    CHECK(shakti_diag_ring_push(NULL, SHAKTI_DIAG_LVL_INFO, 0ULL, "x") == 0, "NULL ring push rejected");
    CHECK(shakti_diag_ring_push(&ring, SHAKTI_DIAG_LVL_INFO, 0ULL, NULL) == 0, "NULL msg rejected");
    CHECK(shakti_diag_ring_push(&ring, SHAKTI_DIAG_LVL_INFO, 0ULL, "") == 0, "empty msg rejected");
    CHECK(shakti_diag_ring_push(&ring, 0U, 0ULL, "bad") == 0, "level 0 rejected");
    CHECK(shakti_diag_ring_push(&ring, 5U, 0ULL, "bad") == 0, "level 5 rejected");
    CHECK(ring.rejected_count == 4ULL && ring.count == 0ULL && ring.next_seq == 1ULL,
          "4 invalid pushes counted in rejected_count without advancing next_seq");

    /* Out-of-bounds get on empty ring */
    CHECK(shakti_diag_ring_get(&ring, 0U, &rec) == 0, "get index 0 on empty ring rejected");
    CHECK(shakti_diag_ring_get(&ring, 0U, NULL) == 0, "get NULL out rejected");
}

static void test_unterminated_and_truncation_bounds(void)
{
    struct shakti_diag_ring ring;
    struct shakti_diag_record rec;
    char raw_no_nul[128];
    size_t i;

    for (i = 0U; i < sizeof(raw_no_nul); i++) {
        raw_no_nul[i] = 'A';
    }

    CHECK(shakti_diag_ring_init(&ring) == 1, "init ring");
    CHECK(shakti_diag_ring_push(&ring, SHAKTI_DIAG_LVL_WARN, 42ULL, raw_no_nul) == 1,
          "push unterminated 128-byte buffer succeeds safely");
    CHECK(shakti_diag_ring_get(&ring, 0U, &rec) == 1, "get record 0");
    CHECK(rec.seq == 1ULL && rec.logical_tick == 42ULL && rec.level == SHAKTI_DIAG_LVL_WARN,
          "record metadata preserved");
    CHECK(rec.truncated == 1U, "unterminated >95 byte string marked truncated");
    CHECK(strlen(rec.msg) == SHAKTI_DIAG_RECORD_MSG_CAP - 1U, "stored exact max 95 chars + NUL");

    /* Exact fit (95 chars + NUL) must NOT mark truncated */
    raw_no_nul[SHAKTI_DIAG_RECORD_MSG_CAP - 1U] = '\0';
    CHECK(shakti_diag_ring_push(&ring, SHAKTI_DIAG_LVL_INFO, 43ULL, raw_no_nul) == 1,
          "push exact 95-char string");
    CHECK(shakti_diag_ring_get(&ring, 1U, &rec) == 1, "get record 1");
    CHECK(rec.truncated == 0U, "exact 95-char string not marked truncated");
}

static void test_wraparound_and_overwrite_accounting(void)
{
    struct shakti_diag_ring ring;
    struct shakti_diag_record rec;
    uint32_t i;
    char msg[32];

    CHECK(shakti_diag_ring_init(&ring) == 1, "init ring for wraparound");

    /* Push 100 records into 32-slot ring */
    for (i = 1U; i <= 100U; i++) {
        snprintf(msg, sizeof(msg), "event_%u", i);
        CHECK(shakti_diag_ring_push(&ring, SHAKTI_DIAG_LVL_INFO, (uint64_t)i * 10ULL, msg) == 1,
              "push sequential event");
    }

    CHECK(ring.count == SHAKTI_DIAG_RING_SLOTS, "used count capped at 32");
    CHECK(ring.total_pushed == 100ULL, "total_pushed=100");
    CHECK(ring.overwritten_count == 68ULL, "overwritten_count=68");
    CHECK(ring.next_seq == 101ULL, "next_seq=101");

    /* Oldest live record (index 0) must be seq 69, newest (index 31) must be seq 100 */
    CHECK(shakti_diag_ring_get(&ring, 0U, &rec) == 1, "get oldest live");
    CHECK(rec.seq == 69ULL && strcmp(rec.msg, "event_69") == 0, "oldest live is event_69");

    CHECK(shakti_diag_ring_get(&ring, 31U, &rec) == 1, "get newest live");
    CHECK(rec.seq == 100ULL && strcmp(rec.msg, "event_100") == 0, "newest live is event_100");

    CHECK(shakti_diag_ring_get(&ring, 32U, &rec) == 0, "get index 32 out of bounds rejected");
}

static void test_plain_text_status_and_canary(void)
{
    struct shakti_diag_ring ring;
    struct shakti_diag_record rec;
    struct shakti_diag_buf buf;
    char guard_area[128];
    char small_backing[24];
    size_t i;

    for (i = 0U; i < sizeof(guard_area); i++) {
        guard_area[i] = (char)0x5A;
    }

    CHECK(shakti_diag_ring_init(&ring) == 1, "init ring");
    CHECK(shakti_diag_ring_push(&ring, SHAKTI_DIAG_LVL_ERROR, 7ULL, "disk_io_timeout") == 1,
          "push error event");
    CHECK(shakti_diag_ring_push(&ring, SHAKTI_DIAG_LVL_INFO, 8ULL, NULL) == 0,
          "push NULL increments rejected");

    /* Format status into guarded slice [2..125] (120 bytes) */
    CHECK(shakti_diag_init(&buf, &guard_area[2], 120U) == 1, "init guarded buf");
    CHECK(shakti_diag_ring_format_status(&ring, &buf) == 1, "format status fits");
    CHECK(strcmp(buf.data,
          "DIAG_RING: cap=32 used=1 total=1 overwritten=0 rejected=1 next_seq=2\r\n") == 0,
          "exact plain-text status line");
    CHECK(guard_area[0] == (char)0x5A && guard_area[1] == (char)0x5A, "pre-canary intact");
    CHECK(guard_area[122] == (char)0x5A && guard_area[123] == (char)0x5A, "post-canary intact");

    /* Format single record */
    CHECK(shakti_diag_ring_get(&ring, 0U, &rec) == 1, "get record 0");
    CHECK(shakti_diag_init(&buf, &guard_area[2], 120U) == 1, "re-init guarded buf");
    CHECK(shakti_diag_ring_format_record(&rec, &buf) == 1, "format record fits");
    CHECK(strcmp(buf.data,
          "DIAG: seq=1 tick=7 level=ERROR msg=disk_io_timeout\r\n") == 0,
          "exact plain-text record line");

    /* Small buffer truncation must return 0 and preserve NUL */
    CHECK(shakti_diag_init(&buf, small_backing, sizeof(small_backing)) == 1, "init small buf");
    CHECK(shakti_diag_ring_format_status(&ring, &buf) == 0, "status truncates cleanly on 24B buf");
    CHECK(buf.truncated == 1 && buf.len == 23U && small_backing[23] == '\0',
          "small buffer NUL terminated and flagged truncated");
}

int main(void)
{
    test_init_and_invalid_push_guards();
    test_unterminated_and_truncation_bounds();
    test_wraparound_and_overwrite_accounting();
    test_plain_text_status_and_canary();

    printf("TEST_DIAG_RING: run=%d failed=%d status=%s\n",
           g_tests_run, g_tests_failed, (g_tests_failed == 0) ? "PASS" : "FAIL");
    return (g_tests_failed == 0) ? 0 : 1;
}
