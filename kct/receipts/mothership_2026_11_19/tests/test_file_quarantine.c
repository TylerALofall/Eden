#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "file_quarantine.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define CHECK(cond, msg) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg)); \
    } \
} while (0)

static void test_import_reconstruct_and_provenance(void)
{
    struct shakti_quarantine_store store;
    const uint8_t dirty_payload[] = { 'H', 'e', 'l', 0x00, 0x1B, 'l', 'o', '\n', (uint8_t)0xFF };
    uint8_t raw_out[64];
    char recon_out[64];
    size_t raw_len = 0U;
    size_t recon_len = 0U;
    uint64_t pin = 0ULL;
    struct shakti_diag_buf buf;
    char sbuf[160];

    CHECK(shakti_fq_init(&store) == 1, "init store OK");

    CHECK(shakti_fq_import(&store, "note_01.txt", "serial_import:2026-11-18",
                           dirty_payload, sizeof(dirty_payload)) == SHAKTI_FQ_OK,
          "import valid file OK");
    CHECK(store.entries[0].trust_state == SHAKTI_TRUST_QUARANTINED, "starts quarantined");
    CHECK(store.entries[0].exec_allowed == 0U, "exec_allowed is 0");

    /* Reconstruct strips NUL, ESC (0x1B), and 0xFF while preserving raw_data untouched */
    CHECK(shakti_fq_reconstruct_ascii(&store, "note_01.txt", recon_out, sizeof(recon_out), &recon_len) == SHAKTI_FQ_OK,
          "reconstruct OK");
    CHECK(recon_len == 6U && strcmp(recon_out, "Hello\n") == 0, "reconstructed clean ASCII");
    CHECK(store.entries[0].trust_state == SHAKTI_TRUST_RECONSTRUCTED, "marked reconstructed");
    CHECK(store.entries[0].exec_allowed == 0U, "still non-executable after reconstruction");

    /* Original raw bytes and pin must be intact */
    CHECK(shakti_fq_read_raw(&store, "note_01.txt", raw_out, sizeof(raw_out), &raw_len, &pin) == SHAKTI_FQ_OK,
          "read raw OK");
    CHECK(raw_len == sizeof(dirty_payload) && memcmp(raw_out, dirty_payload, sizeof(dirty_payload)) == 0,
          "original raw bytes preserved verbatim");

    /* Attempt executable promotion -> must be refused */
    CHECK(shakti_fq_request_exec(&store, "note_01.txt") == SHAKTI_FQ_ERR_EXEC_FORBIDDEN,
          "executable promotion refused");

    CHECK(shakti_diag_init(&buf, sbuf, sizeof(sbuf)) == 1, "init summary buf");
    CHECK(shakti_fq_format_summary(&store, &buf) == 1, "format summary OK");
    CHECK(strcmp(buf.data,
          "FILE_QUARANTINE: cap=16 used=1 quar=0 recon=1 rej=0 exec_den=1\r\n") == 0,
          "exact plain-text summary");
}

static void test_adversarial_names_sizes_and_capacity(void)
{
    struct shakti_quarantine_store store;
    const uint8_t sample[4] = { 'a', 'b', 'c', 'd' };
    uint8_t big[SHAKTI_FQ_DATA_CAP + 1U];
    uint32_t i;
    char name[SHAKTI_FQ_NAME_CAP];

    memset(big, 'Z', sizeof(big));
    CHECK(shakti_fq_init(&store) == 1, "init store");

    /* Path traversal & unsafe filenames */
    CHECK(shakti_fq_import(&store, "../etc/passwd", "untrusted", sample, 4U) == SHAKTI_FQ_ERR_BAD_NAME,
          "path traversal rejected");
    CHECK(shakti_fq_import(&store, ".hidden", "untrusted", sample, 4U) == SHAKTI_FQ_ERR_BAD_NAME,
          "leading dot rejected");
    CHECK(shakti_fq_import(&store, "a..b.txt", "untrusted", sample, 4U) == SHAKTI_FQ_ERR_BAD_NAME,
          "double-dot rejected");
    CHECK(shakti_fq_import(&store, "dir/file.txt", "untrusted", sample, 4U) == SHAKTI_FQ_ERR_BAD_NAME,
          "slash rejected");

    /* Bad provenance & bad sizes */
    CHECK(shakti_fq_import(&store, "ok.txt", "", sample, 4U) == SHAKTI_FQ_ERR_BAD_PROVENANCE,
          "empty provenance rejected");
    CHECK(shakti_fq_import(&store, "ok.txt", "prov", sample, 0U) == SHAKTI_FQ_ERR_BAD_SIZE,
          "zero-byte import rejected");
    CHECK(shakti_fq_import(&store, "ok.txt", "prov", big, sizeof(big)) == SHAKTI_FQ_ERR_BAD_SIZE,
          "oversized (>1024B) import rejected");

    /* Fill all 16 slots */
    for (i = 0U; i < SHAKTI_FQ_MAX_FILES; i++) {
        snprintf(name, sizeof(name), "file_%02u.txt", i);
        CHECK(shakti_fq_import(&store, name, "batch_test", sample, 4U) == SHAKTI_FQ_OK, "fill slot");
    }

    /* Duplicate and 17th file */
    CHECK(shakti_fq_import(&store, "file_00.txt", "batch_test", sample, 4U) == SHAKTI_FQ_ERR_DUPLICATE,
          "duplicate filename rejected");
    CHECK(shakti_fq_import(&store, "file_16.txt", "batch_test", sample, 4U) == SHAKTI_FQ_ERR_CAPACITY,
          "17th file rejected with ERR_CAPACITY");
    CHECK(store.count == SHAKTI_FQ_MAX_FILES && store.rejected_imports == 9ULL,
          "exact count=16 and rejected_imports=9");
}

int main(void)
{
    test_import_reconstruct_and_provenance();
    test_adversarial_names_sizes_and_capacity();

    printf("TEST_FILE_QUARANTINE: run=%d failed=%d status=%s\n",
           g_tests_run, g_tests_failed, (g_tests_failed == 0) ? "PASS" : "FAIL");
    return (g_tests_failed == 0) ? 0 : 1;
}
