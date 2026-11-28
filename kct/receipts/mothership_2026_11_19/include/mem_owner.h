#ifndef SHAKTI_MEM_OWNER_H
#define SHAKTI_MEM_OWNER_H

#include <stddef.h>
#include <stdint.h>
#include "mem_map.h"
#include "diag_fmt.h"

/*
 * Milestone 2 Task 2 (M2-T2):
 * Fixed-capacity physical memory ownership and shared-region contract table.
 *
 * Every named region specifies:
 *   Owner, Readers, Writers, Capacity, Lifetime, Synchronization, Validation.
 */

#define SHAKTI_MEM_OWNER_MAX_REGIONS 32U
#define SHAKTI_REGION_NAME_CAP       32U
#define SHAKTI_PAGE_SIZE_4K          4096ULL

/* Actor bitmasks */
#define SHAKTI_ACTOR_NONE      0x00U
#define SHAKTI_ACTOR_KERNEL    0x01U
#define SHAKTI_ACTOR_SHELL     0x02U
#define SHAKTI_ACTOR_SHAKTI    0x04U
#define SHAKTI_ACTOR_DEVICE    0x08U
#define SHAKTI_ACTOR_ALL_VALID 0x0FU

/* Region lifetimes */
#define SHAKTI_LIFE_BOOT_STATIC 1U
#define SHAKTI_LIFE_SESSION     2U
#define SHAKTI_LIFE_BOUNDED_MSG 3U

/* Synchronization modes */
#define SHAKTI_SYNC_NONE_RO     1U /* Immutable / kernel-owned read-only observation */
#define SHAKTI_SYNC_SEQ_LOCK    2U /* Single-writer sequence-numbered snapshot */
#define SHAKTI_SYNC_RING_HEAD   3U /* Bounded SPSC ring buffer */

/* Validation rules */
#define SHAKTI_VAL_STATIC_RO    1U /* Read-only to non-owners; no external writers */
#define SHAKTI_VAL_BOUNDED_TEXT 2U /* Bounded NUL-terminated text */
#define SHAKTI_VAL_MAGIC_CRC    3U /* Header magic + FNV-1a/checksum validated */

/* Explicit status codes */
#define SHAKTI_OWN_OK                 0
#define SHAKTI_OWN_ERR_NULL           1
#define SHAKTI_OWN_ERR_NAME           2
#define SHAKTI_OWN_ERR_DUPLICATE_NAME 3
#define SHAKTI_OWN_ERR_ALIGNMENT      4
#define SHAKTI_OWN_ERR_OVERFLOW       5
#define SHAKTI_OWN_ERR_NOT_AVAILABLE  6
#define SHAKTI_OWN_ERR_OVERLAP        7
#define SHAKTI_OWN_ERR_POLICY         8
#define SHAKTI_OWN_ERR_CAPACITY       9

struct shakti_mem_owner_region {
    char     name[SHAKTI_REGION_NAME_CAP];
    uint64_t base_phys;
    uint64_t capacity_bytes;
    uint64_t end_phys_excl;
    uint32_t owner;           /* Exactly one SHAKTI_ACTOR_* bit */
    uint32_t readers_mask;    /* Bitmask of permitted readers */
    uint32_t writers_mask;    /* Bitmask of permitted writers */
    uint32_t lifetime;        /* SHAKTI_LIFE_* */
    uint32_t sync_mode;       /* SHAKTI_SYNC_* */
    uint32_t validation_rule; /* SHAKTI_VAL_* */
};

struct shakti_mem_owner_table {
    struct shakti_mem_owner_region regions[SHAKTI_MEM_OWNER_MAX_REGIONS];
    size_t   count;
    uint64_t total_claimed_bytes;
    uint64_t rejected_claims;
};

/* Initializes ownership table to empty state. Returns 1 on success, 0 on NULL. */
int shakti_mem_owner_init(struct shakti_mem_owner_table *table);

/*
 * Claims and validates a named physical memory region against `map`.
 * Enforces:
 *  - Non-empty unique name (< 32 bytes, NUL-terminated within scan bound).
 *  - 4 KiB page alignment on base_phys and capacity_bytes (> 0).
 *  - No 64-bit unsigned wraparound.
 *  - Full containment in SHAKTI_MMAP_TYPE_AVAILABLE RAM (rejects reserved/holes).
 *  - Zero overlap with any previously claimed region.
 *  - Strict actor/permission policy:
 *      * owner must be a single valid actor bit.
 *      * readers_mask / writers_mask must contain only valid actor bits.
 *      * SHAKTI_SYNC_NONE_RO or SHAKTI_VAL_STATIC_RO forbids non-kernel writers
 *        and forbids any writers != SHAKTI_ACTOR_NONE when sync is NONE_RO.
 *      * A kernel-owned region may only grant non-kernel write permission if
 *        lifetime == SHAKTI_LIFE_BOUNDED_MSG and sync_mode == SHAKTI_SYNC_RING_HEAD.
 *
 * Returns SHAKTI_OWN_OK (0) on success, or SHAKTI_OWN_ERR_* (and increments
 * table->rejected_claims) on failure.
 */
int shakti_mem_owner_claim(
    struct shakti_mem_owner_table *table,
    const struct shakti_mem_map *map,
    const struct shakti_mem_owner_region *spec
);

/* By-copy lookup of a named region. Returns 1 if found, 0 otherwise. */
int shakti_mem_owner_find(
    const struct shakti_mem_owner_table *table,
    const char *name,
    struct shakti_mem_owner_region *out
);

/* Capability checks for a named region and single actor bit. Returns 1 if allowed, 0 otherwise. */
int shakti_mem_owner_can_read(
    const struct shakti_mem_owner_table *table,
    const char *name,
    uint32_t actor
);

int shakti_mem_owner_can_write(
    const struct shakti_mem_owner_table *table,
    const char *name,
    uint32_t actor
);

/* Formats plain-text summary into `out`. Returns 1 if fit without truncation, 0 otherwise. */
int shakti_mem_owner_format_summary(
    const struct shakti_mem_owner_table *table,
    struct shakti_diag_buf *out
);

#endif /* SHAKTI_MEM_OWNER_H */
