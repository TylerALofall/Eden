#ifndef SHAKTI_FILE_QUARANTINE_H
#define SHAKTI_FILE_QUARANTINE_H

#include <stddef.h>
#include <stdint.h>
#include "diag_fmt.h"

/*
 * Milestone 3 Task 2 (M3-T2):
 * Fixed-capacity RAM file workspace and untrusted-import quarantine table.
 *
 * Security & provenance contract:
 * - Zero heap allocation.
 * - Imported files are stored as untrusted data with provenance and FNV-1a pin.
 * - Reconstruction strips unsafe control bytes into a separate output buffer
 *   while preserving the original raw input untouched.
 * - Imported or reconstructed content can NEVER be promoted to executable code.
 */

#define SHAKTI_FQ_MAX_FILES 16U
#define SHAKTI_FQ_NAME_CAP  32U
#define SHAKTI_FQ_PROV_CAP  64U
#define SHAKTI_FQ_DATA_CAP  1024U

#define SHAKTI_TRUST_QUARANTINED   1U
#define SHAKTI_TRUST_RECONSTRUCTED 2U

#define SHAKTI_FQ_OK                 0
#define SHAKTI_FQ_ERR_NULL           1
#define SHAKTI_FQ_ERR_BAD_NAME       2
#define SHAKTI_FQ_ERR_BAD_PROVENANCE 3
#define SHAKTI_FQ_ERR_BAD_SIZE       4
#define SHAKTI_FQ_ERR_DUPLICATE      5
#define SHAKTI_FQ_ERR_CAPACITY       6
#define SHAKTI_FQ_ERR_NOT_FOUND      7
#define SHAKTI_FQ_ERR_EXEC_FORBIDDEN 8

struct shakti_fq_entry {
    char     name[SHAKTI_FQ_NAME_CAP];
    char     provenance[SHAKTI_FQ_PROV_CAP];
    uint8_t  raw_data[SHAKTI_FQ_DATA_CAP];
    size_t   raw_len;
    uint64_t raw_fnv1a64;
    uint32_t trust_state;  /* SHAKTI_TRUST_* */
    uint8_t  exec_allowed; /* Always 0 */
    uint8_t  reconstructed;
    uint8_t  reserved[2];
};

struct shakti_quarantine_store {
    struct shakti_fq_entry entries[SHAKTI_FQ_MAX_FILES];
    size_t   count;
    uint64_t rejected_imports;
    uint64_t policy_rejections;
};

int shakti_fq_init(struct shakti_quarantine_store *store);

int shakti_fq_import(
    struct shakti_quarantine_store *store,
    const char *name,
    const char *provenance,
    const uint8_t *raw_bytes,
    size_t raw_len
);

int shakti_fq_read_raw(
    const struct shakti_quarantine_store *store,
    const char *name,
    uint8_t *out_buf,
    size_t out_cap,
    size_t *out_len,
    uint64_t *out_pin
);

/*
 * Reconstructs quarantined bytes into printable ASCII (0x20..0x7E, '\n', '\t')
 * inside caller-owned `out_text`, leaving original `raw_data` untouched.
 */
int shakti_fq_reconstruct_ascii(
    struct shakti_quarantine_store *store,
    const char *name,
    char *out_text,
    size_t out_cap,
    size_t *out_len
);

/* Always refuses executable promotion (returns SHAKTI_FQ_ERR_EXEC_FORBIDDEN). */
int shakti_fq_request_exec(
    struct shakti_quarantine_store *store,
    const char *name
);

int shakti_fq_format_summary(
    const struct shakti_quarantine_store *store,
    struct shakti_diag_buf *out
);

#endif /* SHAKTI_FILE_QUARANTINE_H */
