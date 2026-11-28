#ifndef SHAKTI_MEM_MAP_H
#define SHAKTI_MEM_MAP_H

#include <stddef.h>
#include <stdint.h>

/*
 * Milestone 1 Task 2 (M1-T2):
 * Freestanding Multiboot2 physical memory-map parser and validator.
 *
 * Reference: GNU Multiboot2 Specification v2.0, Section 3.6.8 (Memory map)
 * https://www.gnu.org/software/grub/manual/multiboot2/multiboot.html
 */

#define SHAKTI_MB2_TAG_END         0U
#define SHAKTI_MB2_TAG_MMAP        6U

#define SHAKTI_MMAP_TYPE_AVAILABLE        1U
#define SHAKTI_MMAP_TYPE_RESERVED         2U
#define SHAKTI_MMAP_TYPE_ACPI_RECLAIMABLE 3U
#define SHAKTI_MMAP_TYPE_NVS              4U
#define SHAKTI_MMAP_TYPE_BADRAM           5U

/* Maximum physical memory descriptors stored in our fixed-capacity table */
#define SHAKTI_MEM_MAP_MAX_ENTRIES 64U

/* Maximum total byte size of a Multiboot2 info buffer we will scan (64 KiB) */
#define SHAKTI_MB2_INFO_MAX_BYTES  65536U

/* Explicit status codes returned by shakti_mem_map_parse_mb2() */
#define SHAKTI_MMAP_OK                  0
#define SHAKTI_MMAP_ERR_NULL            1
#define SHAKTI_MMAP_ERR_ALIGNMENT       2
#define SHAKTI_MMAP_ERR_TOTAL_SIZE      3
#define SHAKTI_MMAP_ERR_TAG_BOUNDS      4
#define SHAKTI_MMAP_ERR_MISSING_END     5
#define SHAKTI_MMAP_ERR_MISSING_MMAP    6
#define SHAKTI_MMAP_ERR_ENTRY_SIZE      7
#define SHAKTI_MMAP_ERR_ZERO_LENGTH     8
#define SHAKTI_MMAP_ERR_ADDR_OVERFLOW   9
#define SHAKTI_MMAP_ERR_CAPACITY       10
#define SHAKTI_MMAP_ERR_OVERLAP        11

struct shakti_mem_region {
    uint64_t base_phys;
    uint64_t length;
    uint64_t end_phys_excl; /* Validated base_phys + length (no wrap) */
    uint32_t type;          /* SHAKTI_MMAP_TYPE_* */
    uint32_t reserved;
};

struct shakti_mem_map {
    struct shakti_mem_region entries[SHAKTI_MEM_MAP_MAX_ENTRIES];
    size_t   count;
    uint64_t total_available_bytes;
    uint64_t total_reserved_bytes;
};

/*
 * Parses a raw Multiboot2 boot information structure at `mb2_info_buf`,
 * extracts the memory map tag (type 6), validates every entry against
 * zero-length, 64-bit unsigned wraparound, capacity exhaustion, and
 * overlapping physical ranges, and populates `out_map`.
 *
 * Returns SHAKTI_MMAP_OK (0) on success, or a non-zero SHAKTI_MMAP_ERR_* code.
 * On any error, `out_map->count` is set to 0 (benched on failure, never half-valid).
 */
int shakti_mem_map_parse_mb2(const void *mb2_info_buf, struct shakti_mem_map *out_map);

/*
 * Verifies that a physical range [start_phys, end_phys_excl) lies completely
 * within a single SHAKTI_MMAP_TYPE_AVAILABLE region in `map`.
 * Returns 1 if completely contained in usable RAM, 0 otherwise.
 */
int shakti_mem_map_range_is_available(
    const struct shakti_mem_map *map,
    uint64_t start_phys,
    uint64_t end_phys_excl
);

#endif /* SHAKTI_MEM_MAP_H */
