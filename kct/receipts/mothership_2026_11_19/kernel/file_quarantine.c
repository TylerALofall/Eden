#include "file_quarantine.h"

#define FNV1A64_OFFSET 14695981039346656037ULL
#define FNV1A64_PRIME  1099511628211ULL

static uint64_t fnv1a64_bytes(const uint8_t *data, size_t len)
{
    uint64_t h = FNV1A64_OFFSET;
    size_t i;
    for (i = 0U; i < len; i++) {
        h ^= (uint64_t)data[i];
        h *= FNV1A64_PRIME;
    }
    return h;
}

static int is_safe_name_char(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '.' || c == '_' || c == '-') {
        return 1;
    }
    return 0;
}

static int validate_and_copy_name(char dst[SHAKTI_FQ_NAME_CAP], const char *src)
{
    size_t i;
    if (src == NULL || src[0] == '\0' || src[0] == '.') {
        return 0;
    }
    for (i = 0U; i < SHAKTI_FQ_NAME_CAP - 1U; i++) {
        if (src[i] == '\0') {
            dst[i] = '\0';
            while (i + 1U < SHAKTI_FQ_NAME_CAP) {
                i++;
                dst[i] = '\0';
            }
            return 1;
        }
        if (!is_safe_name_char(src[i])) {
            return 0;
        }
        /* Reject ".." anywhere in filename */
        if (src[i] == '.' && i > 0U && src[i - 1U] == '.') {
            return 0;
        }
        dst[i] = src[i];
    }
    if (src[SHAKTI_FQ_NAME_CAP - 1U] != '\0') {
        return 0;
    }
    dst[SHAKTI_FQ_NAME_CAP - 1U] = '\0';
    return 1;
}

static int validate_and_copy_prov(char dst[SHAKTI_FQ_PROV_CAP], const char *src)
{
    size_t i;
    if (src == NULL || src[0] == '\0') {
        return 0;
    }
    for (i = 0U; i < SHAKTI_FQ_PROV_CAP - 1U; i++) {
        if (src[i] == '\0') {
            dst[i] = '\0';
            while (i + 1U < SHAKTI_FQ_PROV_CAP) {
                i++;
                dst[i] = '\0';
            }
            return 1;
        }
        if ((uint8_t)src[i] < 0x20U || (uint8_t)src[i] > 0x7EU) {
            return 0;
        }
        dst[i] = src[i];
    }
    if (src[SHAKTI_FQ_PROV_CAP - 1U] != '\0') {
        return 0;
    }
    dst[SHAKTI_FQ_PROV_CAP - 1U] = '\0';
    return 1;
}

static int str_eq_name(const char a[SHAKTI_FQ_NAME_CAP], const char b[SHAKTI_FQ_NAME_CAP])
{
    size_t i;
    for (i = 0U; i < SHAKTI_FQ_NAME_CAP; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
        if (a[i] == '\0') {
            return 1;
        }
    }
    return 0;
}

static int find_slot(const struct shakti_quarantine_store *store, const char *name, size_t *out_idx)
{
    char clean_name[SHAKTI_FQ_NAME_CAP];
    size_t i;
    if (store == NULL || store->count > SHAKTI_FQ_MAX_FILES || out_idx == NULL) {
        return 0;
    }
    if (!validate_and_copy_name(clean_name, name)) {
        return 0;
    }
    for (i = 0U; i < store->count; i++) {
        if (str_eq_name(store->entries[i].name, clean_name)) {
            *out_idx = i;
            return 1;
        }
    }
    return 0;
}

int shakti_fq_init(struct shakti_quarantine_store *store)
{
    size_t i;
    size_t j;
    if (store == NULL) {
        return 0;
    }
    store->count = 0U;
    store->rejected_imports = 0ULL;
    store->policy_rejections = 0ULL;
    for (i = 0U; i < SHAKTI_FQ_MAX_FILES; i++) {
        for (j = 0U; j < SHAKTI_FQ_NAME_CAP; j++) { store->entries[i].name[j] = '\0'; }
        for (j = 0U; j < SHAKTI_FQ_PROV_CAP; j++) { store->entries[i].provenance[j] = '\0'; }
        for (j = 0U; j < SHAKTI_FQ_DATA_CAP; j++) { store->entries[i].raw_data[j] = 0U; }
        store->entries[i].raw_len = 0U;
        store->entries[i].raw_fnv1a64 = 0ULL;
        store->entries[i].trust_state = 0U;
        store->entries[i].exec_allowed = 0U;
        store->entries[i].reconstructed = 0U;
        store->entries[i].reserved[0] = 0U;
        store->entries[i].reserved[1] = 0U;
    }
    return 1;
}

int shakti_fq_import(
    struct shakti_quarantine_store *store,
    const char *name,
    const char *provenance,
    const uint8_t *raw_bytes,
    size_t raw_len
)
{
    char clean_name[SHAKTI_FQ_NAME_CAP];
    char clean_prov[SHAKTI_FQ_PROV_CAP];
    size_t i;
    struct shakti_fq_entry *dst;

    if (store == NULL) {
        return SHAKTI_FQ_ERR_NULL;
    }
    if (raw_bytes == NULL || store->count > SHAKTI_FQ_MAX_FILES) {
        store->rejected_imports++;
        return SHAKTI_FQ_ERR_NULL;
    }
    if (!validate_and_copy_name(clean_name, name)) {
        store->rejected_imports++;
        return SHAKTI_FQ_ERR_BAD_NAME;
    }
    if (!validate_and_copy_prov(clean_prov, provenance)) {
        store->rejected_imports++;
        return SHAKTI_FQ_ERR_BAD_PROVENANCE;
    }
    if (raw_len == 0U || raw_len > SHAKTI_FQ_DATA_CAP) {
        store->rejected_imports++;
        return SHAKTI_FQ_ERR_BAD_SIZE;
    }
    for (i = 0U; i < store->count; i++) {
        if (str_eq_name(store->entries[i].name, clean_name)) {
            store->rejected_imports++;
            return SHAKTI_FQ_ERR_DUPLICATE;
        }
    }
    if (store->count >= SHAKTI_FQ_MAX_FILES) {
        store->rejected_imports++;
        return SHAKTI_FQ_ERR_CAPACITY;
    }

    dst = &store->entries[store->count];
    for (i = 0U; i < SHAKTI_FQ_NAME_CAP; i++) { dst->name[i] = clean_name[i]; }
    for (i = 0U; i < SHAKTI_FQ_PROV_CAP; i++) { dst->provenance[i] = clean_prov[i]; }
    for (i = 0U; i < raw_len; i++) { dst->raw_data[i] = raw_bytes[i]; }
    dst->raw_len = raw_len;
    dst->raw_fnv1a64 = fnv1a64_bytes(raw_bytes, raw_len);
    dst->trust_state = SHAKTI_TRUST_QUARANTINED;
    dst->exec_allowed = 0U;
    dst->reconstructed = 0U;
    store->count++;
    return SHAKTI_FQ_OK;
}

int shakti_fq_read_raw(
    const struct shakti_quarantine_store *store,
    const char *name,
    uint8_t *out_buf,
    size_t out_cap,
    size_t *out_len,
    uint64_t *out_pin
)
{
    size_t idx = 0U;
    size_t i;
    const struct shakti_fq_entry *ent;

    if (store == NULL || out_buf == NULL || out_len == NULL || out_pin == NULL) {
        return SHAKTI_FQ_ERR_NULL;
    }
    if (!find_slot(store, name, &idx)) {
        return SHAKTI_FQ_ERR_NOT_FOUND;
    }
    ent = &store->entries[idx];
    if (out_cap < ent->raw_len) {
        return SHAKTI_FQ_ERR_BAD_SIZE;
    }
    for (i = 0U; i < ent->raw_len; i++) {
        out_buf[i] = ent->raw_data[i];
    }
    *out_len = ent->raw_len;
    *out_pin = ent->raw_fnv1a64;
    return SHAKTI_FQ_OK;
}

int shakti_fq_reconstruct_ascii(
    struct shakti_quarantine_store *store,
    const char *name,
    char *out_text,
    size_t out_cap,
    size_t *out_len
)
{
    size_t idx = 0U;
    size_t i;
    size_t w = 0U;
    struct shakti_fq_entry *ent;

    if (store == NULL || out_text == NULL || out_len == NULL || out_cap == 0U) {
        return SHAKTI_FQ_ERR_NULL;
    }
    if (!find_slot(store, name, &idx)) {
        return SHAKTI_FQ_ERR_NOT_FOUND;
    }

    ent = &store->entries[idx];
    for (i = 0U; i < ent->raw_len; i++) {
        uint8_t b = ent->raw_data[i];
        int keep = ((b >= 0x20U && b <= 0x7EU) || b == '\n' || b == '\t') ? 1 : 0;
        if (keep) {
            if (w + 1U >= out_cap) {
                out_text[w] = '\0';
                *out_len = w;
                return SHAKTI_FQ_ERR_BAD_SIZE;
            }
            out_text[w] = (char)b;
            w++;
        }
    }
    out_text[w] = '\0';
    *out_len = w;
    ent->reconstructed = 1U;
    ent->trust_state = SHAKTI_TRUST_RECONSTRUCTED;
    ent->exec_allowed = 0U; /* Still untrusted, never executable */
    return SHAKTI_FQ_OK;
}

int shakti_fq_request_exec(
    struct shakti_quarantine_store *store,
    const char *name
)
{
    size_t idx = 0U;
    if (store == NULL) {
        return SHAKTI_FQ_ERR_NULL;
    }
    store->policy_rejections++;
    if (!find_slot(store, name, &idx)) {
        return SHAKTI_FQ_ERR_NOT_FOUND;
    }
    return SHAKTI_FQ_ERR_EXEC_FORBIDDEN;
}

int shakti_fq_format_summary(
    const struct shakti_quarantine_store *store,
    struct shakti_diag_buf *out
)
{
    size_t i;
    uint64_t q_cnt = 0ULL;
    uint64_t r_cnt = 0ULL;
    int ok = 1;

    if (store == NULL || out == NULL || store->count > SHAKTI_FQ_MAX_FILES) {
        return 0;
    }
    for (i = 0U; i < store->count; i++) {
        if (store->entries[i].trust_state == SHAKTI_TRUST_RECONSTRUCTED) {
            r_cnt++;
        } else {
            q_cnt++;
        }
    }

    if (!shakti_diag_puts_bounded(out, "FILE_QUARANTINE: cap=", 21U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)SHAKTI_FQ_MAX_FILES)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " used=", 6U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)store->count)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " quar=", 6U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, q_cnt)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " recon=", 7U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, r_cnt)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " rej=", 5U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, store->rejected_imports)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " exec_den=", 10U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, store->policy_rejections)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }
    return (ok && !out->truncated) ? 1 : 0;
}
