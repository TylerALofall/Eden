#include "mem_map.h"

/* Read little-endian 32-bit unsigned integer from byte pointer */
static uint32_t read_u32_le(const uint8_t *p)
{
    return (uint32_t)p[0] |
           ((uint32_t)p[1] << 8U) |
           ((uint32_t)p[2] << 16U) |
           ((uint32_t)p[3] << 24U);
}

/* Read little-endian 64-bit unsigned integer from byte pointer */
static uint64_t read_u64_le(const uint8_t *p)
{
    uint64_t lo = (uint64_t)read_u32_le(p);
    uint64_t hi = (uint64_t)read_u32_le(p + 4);
    return lo | (hi << 32U);
}

static void reset_map(struct shakti_mem_map *map)
{
    size_t i;
    if (map == NULL) {
        return;
    }
    map->count = 0U;
    map->total_available_bytes = 0ULL;
    map->total_reserved_bytes = 0ULL;
    for (i = 0U; i < SHAKTI_MEM_MAP_MAX_ENTRIES; i++) {
        map->entries[i].base_phys = 0ULL;
        map->entries[i].length = 0ULL;
        map->entries[i].end_phys_excl = 0ULL;
        map->entries[i].type = 0U;
        map->entries[i].reserved = 0U;
    }
}

static int parse_mmap_tag(
    const uint8_t *tag_ptr,
    uint32_t tag_size,
    struct shakti_mem_map *out_map
)
{
    uint32_t entry_size;
    uint32_t offset;

    /* Multiboot2 mmap tag header is 16 bytes: type(4), size(4), entry_size(4), entry_version(4) */
    if (tag_size < 16U) {
        return SHAKTI_MMAP_ERR_TAG_BOUNDS;
    }

    entry_size = read_u32_le(tag_ptr + 8);
    /* Each Multiboot2 mmap entry is at least 24 bytes and must be a multiple of 8 bytes */
    if (entry_size < 24U || (entry_size & 0x07U) != 0U) {
        return SHAKTI_MMAP_ERR_ENTRY_SIZE;
    }

    /* Payload bytes (tag_size - 16) must be an exact multiple of entry_size */
    if (((tag_size - 16U) % entry_size) != 0U) {
        return SHAKTI_MMAP_ERR_ENTRY_SIZE;
    }

    offset = 16U;
    while (offset + entry_size <= tag_size) {
        const uint8_t *ent = tag_ptr + offset;
        uint64_t base_addr = read_u64_le(ent + 0);
        uint64_t length    = read_u64_le(ent + 8);
        uint32_t type      = read_u32_le(ent + 16);
        uint32_t rsvd      = read_u32_le(ent + 20);
        uint64_t end_excl;
        size_t i;

        if (length == 0ULL) {
            return SHAKTI_MMAP_ERR_ZERO_LENGTH;
        }
        /* Reject 64-bit unsigned wraparound: base_addr + length < base_addr */
        end_excl = base_addr + length;
        if (end_excl < base_addr) {
            return SHAKTI_MMAP_ERR_ADDR_OVERFLOW;
        }

        if (out_map->count >= SHAKTI_MEM_MAP_MAX_ENTRIES) {
            return SHAKTI_MMAP_ERR_CAPACITY;
        }

        /* Reject any overlap with previously admitted entries */
        for (i = 0U; i < out_map->count; i++) {
            uint64_t prev_start = out_map->entries[i].base_phys;
            uint64_t prev_end   = out_map->entries[i].end_phys_excl;
            if (base_addr < prev_end && prev_start < end_excl) {
                return SHAKTI_MMAP_ERR_OVERLAP;
            }
        }

        out_map->entries[out_map->count].base_phys     = base_addr;
        out_map->entries[out_map->count].length        = length;
        out_map->entries[out_map->count].end_phys_excl = end_excl;
        out_map->entries[out_map->count].type          = type;
        out_map->entries[out_map->count].reserved      = rsvd;
        out_map->count++;

        if (type == SHAKTI_MMAP_TYPE_AVAILABLE) {
            if (out_map->total_available_bytes + length < out_map->total_available_bytes) {
                return SHAKTI_MMAP_ERR_ADDR_OVERFLOW;
            }
            out_map->total_available_bytes += length;
        } else {
            if (out_map->total_reserved_bytes + length < out_map->total_reserved_bytes) {
                return SHAKTI_MMAP_ERR_ADDR_OVERFLOW;
            }
            out_map->total_reserved_bytes += length;
        }

        offset += entry_size;
    }

    if (out_map->count == 0U) {
        return SHAKTI_MMAP_ERR_MISSING_MMAP;
    }

    return SHAKTI_MMAP_OK;
}

int shakti_mem_map_parse_mb2(const void *mb2_info_buf, struct shakti_mem_map *out_map)
{
    const uint8_t *base;
    uint32_t total_size;
    uint32_t offset;
    int found_mmap = 0;
    int found_end  = 0;

    if (out_map == NULL) {
        return SHAKTI_MMAP_ERR_NULL;
    }
    reset_map(out_map);

    if (mb2_info_buf == NULL) {
        return SHAKTI_MMAP_ERR_NULL;
    }

    /* Multiboot2 info structure must be 8-byte aligned */
    if (((uintptr_t)mb2_info_buf & 0x07U) != 0U) {
        return SHAKTI_MMAP_ERR_ALIGNMENT;
    }

    base = (const uint8_t *)mb2_info_buf;
    total_size = read_u32_le(base + 0);

    /* Minimum size: 8-byte fixed header + 8-byte end tag = 16 bytes */
    if (total_size < 16U || total_size > SHAKTI_MB2_INFO_MAX_BYTES) {
        return SHAKTI_MMAP_ERR_TOTAL_SIZE;
    }

    offset = 8U;
    while (offset < total_size) {
        uint32_t tag_type;
        uint32_t tag_size;
        uint32_t aligned_size;

        /* Need at least 8 bytes for tag header (type + size) */
        if (offset + 8U > total_size) {
            reset_map(out_map);
            return SHAKTI_MMAP_ERR_TAG_BOUNDS;
        }

        tag_type = read_u32_le(base + offset);
        tag_size = read_u32_le(base + offset + 4U);

        if (tag_size < 8U || offset + tag_size > total_size) {
            reset_map(out_map);
            return SHAKTI_MMAP_ERR_TAG_BOUNDS;
        }

        if (tag_type == SHAKTI_MB2_TAG_END) {
            if (tag_size != 8U) {
                reset_map(out_map);
                return SHAKTI_MMAP_ERR_TAG_BOUNDS;
            }
            found_end = 1;
            break;
        }

        if (tag_type == SHAKTI_MB2_TAG_MMAP) {
            int rc;
            /* Reject duplicate mmap tags */
            if (found_mmap) {
                reset_map(out_map);
                return SHAKTI_MMAP_ERR_TAG_BOUNDS;
            }
            rc = parse_mmap_tag(base + offset, tag_size, out_map);
            if (rc != SHAKTI_MMAP_OK) {
                reset_map(out_map);
                return rc;
            }
            found_mmap = 1;
        }

        /* Advance to next 8-byte aligned offset */
        aligned_size = (tag_size + 7U) & ~7U;
        if (aligned_size < tag_size || offset + aligned_size < offset) {
            reset_map(out_map);
            return SHAKTI_MMAP_ERR_TAG_BOUNDS;
        }
        offset += aligned_size;
    }

    if (!found_end) {
        reset_map(out_map);
        return SHAKTI_MMAP_ERR_MISSING_END;
    }
    if (!found_mmap) {
        reset_map(out_map);
        return SHAKTI_MMAP_ERR_MISSING_MMAP;
    }

    return SHAKTI_MMAP_OK;
}

int shakti_mem_map_range_is_available(
    const struct shakti_mem_map *map,
    uint64_t start_phys,
    uint64_t end_phys_excl
)
{
    size_t i;
    int contained_in_avail = 0;

    if (map == NULL || map->count == 0U || end_phys_excl <= start_phys) {
        return 0;
    }
    /*
     * Conservative availability check:
     * 1. Range must NOT intersect any non-available region (reserved, ACPI, NVS, badram, or unknown).
     * 2. Range must be completely contained within at least one AVAILABLE region.
     */
    for (i = 0U; i < map->count; i++) {
        uint64_t r_start = map->entries[i].base_phys;
        uint64_t r_end   = map->entries[i].end_phys_excl;

        if (map->entries[i].type != SHAKTI_MMAP_TYPE_AVAILABLE) {
            if (start_phys < r_end && r_start < end_phys_excl) {
                return 0;
            }
        } else {
            if (start_phys >= r_start && end_phys_excl <= r_end) {
                contained_in_avail = 1;
            }
        }
    }
    return contained_in_avail;
}
