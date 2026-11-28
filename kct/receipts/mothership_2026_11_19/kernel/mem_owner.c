#include "mem_owner.h"

static int is_single_valid_actor(uint32_t actor)
{
    if (actor == 0U || (actor & ~SHAKTI_ACTOR_ALL_VALID) != 0U) {
        return 0;
    }
    return ((actor & (actor - 1U)) == 0U) ? 1 : 0;
}

static int str_eq_bounded(const char *a, const char *b, size_t max_len)
{
    size_t i;
    for (i = 0U; i < max_len; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
        if (a[i] == '\0') {
            return 1;
        }
    }
    return 0;
}

static int copy_valid_name(char dst[SHAKTI_REGION_NAME_CAP], const char *src)
{
    size_t i;
    if (src == NULL || src[0] == '\0') {
        return 0;
    }
    for (i = 0U; i < SHAKTI_REGION_NAME_CAP - 1U; i++) {
        if (src[i] == '\0') {
            dst[i] = '\0';
            while (i + 1U < SHAKTI_REGION_NAME_CAP) {
                i++;
                dst[i] = '\0';
            }
            return 1;
        }
        dst[i] = src[i];
    }
    /* If src[SHAKTI_REGION_NAME_CAP - 1] is not NUL, name is too long / unterminated */
    if (src[SHAKTI_REGION_NAME_CAP - 1U] != '\0') {
        return 0;
    }
    dst[SHAKTI_REGION_NAME_CAP - 1U] = '\0';
    return 1;
}

int shakti_mem_owner_init(struct shakti_mem_owner_table *table)
{
    size_t i;
    size_t j;
    if (table == NULL) {
        return 0;
    }
    table->count = 0U;
    table->total_claimed_bytes = 0ULL;
    table->rejected_claims = 0ULL;
    for (i = 0U; i < SHAKTI_MEM_OWNER_MAX_REGIONS; i++) {
        for (j = 0U; j < SHAKTI_REGION_NAME_CAP; j++) {
            table->regions[i].name[j] = '\0';
        }
        table->regions[i].base_phys = 0ULL;
        table->regions[i].capacity_bytes = 0ULL;
        table->regions[i].end_phys_excl = 0ULL;
        table->regions[i].owner = 0U;
        table->regions[i].readers_mask = 0U;
        table->regions[i].writers_mask = 0U;
        table->regions[i].lifetime = 0U;
        table->regions[i].sync_mode = 0U;
        table->regions[i].validation_rule = 0U;
    }
    return 1;
}

static int validate_policy(const struct shakti_mem_owner_region *spec)
{
    uint32_t non_owner_writers;

    if (!is_single_valid_actor(spec->owner)) {
        return 0;
    }
    if ((spec->readers_mask & ~SHAKTI_ACTOR_ALL_VALID) != 0U ||
        (spec->writers_mask & ~SHAKTI_ACTOR_ALL_VALID) != 0U) {
        return 0;
    }
    if (spec->lifetime < SHAKTI_LIFE_BOOT_STATIC || spec->lifetime > SHAKTI_LIFE_BOUNDED_MSG) {
        return 0;
    }
    if (spec->sync_mode < SHAKTI_SYNC_NONE_RO || spec->sync_mode > SHAKTI_SYNC_RING_HEAD) {
        return 0;
    }
    if (spec->validation_rule < SHAKTI_VAL_STATIC_RO || spec->validation_rule > SHAKTI_VAL_MAGIC_CRC) {
        return 0;
    }

    /* Read-only / static-RO regions must never permit writers */
    if (spec->sync_mode == SHAKTI_SYNC_NONE_RO && spec->writers_mask != SHAKTI_ACTOR_NONE) {
        return 0;
    }
    if (spec->validation_rule == SHAKTI_VAL_STATIC_RO &&
        (spec->writers_mask & ~spec->owner) != 0U) {
        return 0;
    }

    /*
     * Kernel-owned regions cannot grant external (non-kernel) write access
     * unless explicitly declared as a bounded message channel.
     */
    non_owner_writers = spec->writers_mask & ~spec->owner;
    if (spec->owner == SHAKTI_ACTOR_KERNEL && non_owner_writers != 0U) {
        if (spec->lifetime != SHAKTI_LIFE_BOUNDED_MSG ||
            spec->sync_mode != SHAKTI_SYNC_RING_HEAD) {
            return 0;
        }
    }

    return 1;
}

int shakti_mem_owner_claim(
    struct shakti_mem_owner_table *table,
    const struct shakti_mem_map *map,
    const struct shakti_mem_owner_region *spec
)
{
    char clean_name[SHAKTI_REGION_NAME_CAP];
    uint64_t end_excl;
    size_t i;
    struct shakti_mem_owner_region *dst;

    if (table == NULL) {
        return SHAKTI_OWN_ERR_NULL;
    }
    if (map == NULL || spec == NULL) {
        table->rejected_claims++;
        return SHAKTI_OWN_ERR_NULL;
    }
    if (table->count > SHAKTI_MEM_OWNER_MAX_REGIONS) {
        table->rejected_claims++;
        return SHAKTI_OWN_ERR_CAPACITY;
    }

    if (!copy_valid_name(clean_name, spec->name)) {
        table->rejected_claims++;
        return SHAKTI_OWN_ERR_NAME;
    }

    if (spec->capacity_bytes == 0ULL ||
        (spec->base_phys & (SHAKTI_PAGE_SIZE_4K - 1ULL)) != 0ULL ||
        (spec->capacity_bytes & (SHAKTI_PAGE_SIZE_4K - 1ULL)) != 0ULL) {
        table->rejected_claims++;
        return SHAKTI_OWN_ERR_ALIGNMENT;
    }

    end_excl = spec->base_phys + spec->capacity_bytes;
    if (end_excl < spec->base_phys) {
        table->rejected_claims++;
        return SHAKTI_OWN_ERR_OVERFLOW;
    }

    if (!validate_policy(spec)) {
        table->rejected_claims++;
        return SHAKTI_OWN_ERR_POLICY;
    }

    if (!shakti_mem_map_range_is_available(map, spec->base_phys, end_excl)) {
        table->rejected_claims++;
        return SHAKTI_OWN_ERR_NOT_AVAILABLE;
    }

    for (i = 0U; i < table->count; i++) {
        if (str_eq_bounded(table->regions[i].name, clean_name, SHAKTI_REGION_NAME_CAP)) {
            table->rejected_claims++;
            return SHAKTI_OWN_ERR_DUPLICATE_NAME;
        }
        if (spec->base_phys < table->regions[i].end_phys_excl &&
            table->regions[i].base_phys < end_excl) {
            table->rejected_claims++;
            return SHAKTI_OWN_ERR_OVERLAP;
        }
    }

    if (table->count >= SHAKTI_MEM_OWNER_MAX_REGIONS) {
        table->rejected_claims++;
        return SHAKTI_OWN_ERR_CAPACITY;
    }

    if (table->total_claimed_bytes + spec->capacity_bytes < table->total_claimed_bytes) {
        table->rejected_claims++;
        return SHAKTI_OWN_ERR_OVERFLOW;
    }

    dst = &table->regions[table->count];
    for (i = 0U; i < SHAKTI_REGION_NAME_CAP; i++) {
        dst->name[i] = clean_name[i];
    }
    dst->base_phys = spec->base_phys;
    dst->capacity_bytes = spec->capacity_bytes;
    dst->end_phys_excl = end_excl;
    dst->owner = spec->owner;
    dst->readers_mask = spec->readers_mask;
    dst->writers_mask = spec->writers_mask;
    dst->lifetime = spec->lifetime;
    dst->sync_mode = spec->sync_mode;
    dst->validation_rule = spec->validation_rule;

    table->count++;
    table->total_claimed_bytes += spec->capacity_bytes;
    return SHAKTI_OWN_OK;
}

int shakti_mem_owner_find(
    const struct shakti_mem_owner_table *table,
    const char *name,
    struct shakti_mem_owner_region *out
)
{
    char clean_name[SHAKTI_REGION_NAME_CAP];
    size_t i;
    size_t j;

    if (table == NULL || out == NULL || table->count > SHAKTI_MEM_OWNER_MAX_REGIONS) {
        return 0;
    }
    if (!copy_valid_name(clean_name, name)) {
        return 0;
    }

    for (i = 0U; i < table->count; i++) {
        if (str_eq_bounded(table->regions[i].name, clean_name, SHAKTI_REGION_NAME_CAP)) {
            for (j = 0U; j < SHAKTI_REGION_NAME_CAP; j++) {
                out->name[j] = table->regions[i].name[j];
            }
            out->base_phys = table->regions[i].base_phys;
            out->capacity_bytes = table->regions[i].capacity_bytes;
            out->end_phys_excl = table->regions[i].end_phys_excl;
            out->owner = table->regions[i].owner;
            out->readers_mask = table->regions[i].readers_mask;
            out->writers_mask = table->regions[i].writers_mask;
            out->lifetime = table->regions[i].lifetime;
            out->sync_mode = table->regions[i].sync_mode;
            out->validation_rule = table->regions[i].validation_rule;
            return 1;
        }
    }
    return 0;
}

int shakti_mem_owner_can_read(
    const struct shakti_mem_owner_table *table,
    const char *name,
    uint32_t actor
)
{
    struct shakti_mem_owner_region reg;
    if (!is_single_valid_actor(actor)) {
        return 0;
    }
    if (!shakti_mem_owner_find(table, name, &reg)) {
        return 0;
    }
    return ((reg.readers_mask & actor) != 0U) ? 1 : 0;
}

int shakti_mem_owner_can_write(
    const struct shakti_mem_owner_table *table,
    const char *name,
    uint32_t actor
)
{
    struct shakti_mem_owner_region reg;
    if (!is_single_valid_actor(actor)) {
        return 0;
    }
    if (!shakti_mem_owner_find(table, name, &reg)) {
        return 0;
    }
    return ((reg.writers_mask & actor) != 0U) ? 1 : 0;
}

int shakti_mem_owner_format_summary(
    const struct shakti_mem_owner_table *table,
    struct shakti_diag_buf *out
)
{
    int ok = 1;
    if (table == NULL || out == NULL) {
        return 0;
    }
    if (!shakti_diag_puts_bounded(out, "MEM_OWNER: cap=", 15U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)SHAKTI_MEM_OWNER_MAX_REGIONS)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " used=", 6U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)table->count)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " claimed=", 9U)) { ok = 0; }
    if (!shakti_diag_put_hex64(out, table->total_claimed_bytes)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " rejected=", 10U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, table->rejected_claims)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }
    return (ok && !out->truncated) ? 1 : 0;
}
