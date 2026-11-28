#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "mem_owner.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define CHECK(cond, msg) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg)); \
    } \
} while (0)

static void setup_sample_map(struct shakti_mem_map *map)
{
    memset(map, 0, sizeof(*map));
    map->count = 3U;

    /* 0: Low RAM 0x00000000..0x0009F000 (Available) */
    map->entries[0].base_phys = 0x00000000ULL;
    map->entries[0].length = 0x0009F000ULL;
    map->entries[0].end_phys_excl = 0x0009F000ULL;
    map->entries[0].type = SHAKTI_MMAP_TYPE_AVAILABLE;

    /* 1: BIOS/VGA Reserved 0x0009F000..0x00100000 (Reserved) */
    map->entries[1].base_phys = 0x0009F000ULL;
    map->entries[1].length = 0x00061000ULL;
    map->entries[1].end_phys_excl = 0x00100000ULL;
    map->entries[1].type = SHAKTI_MMAP_TYPE_RESERVED;

    /* 2: High RAM 0x00100000..0x10000000 (Available, 255 MiB) */
    map->entries[2].base_phys = 0x00100000ULL;
    map->entries[2].length = 0x0FF00000ULL;
    map->entries[2].end_phys_excl = 0x10000000ULL;
    map->entries[2].type = SHAKTI_MMAP_TYPE_AVAILABLE;
}

static struct shakti_mem_owner_region make_spec(
    const char *name,
    uint64_t base,
    uint64_t cap,
    uint32_t owner,
    uint32_t readers,
    uint32_t writers,
    uint32_t life,
    uint32_t sync,
    uint32_t val
)
{
    struct shakti_mem_owner_region r;
    memset(&r, 0, sizeof(r));
    if (name != NULL) {
        size_t i;
        for (i = 0U; i < SHAKTI_REGION_NAME_CAP - 1U && name[i] != '\0'; i++) {
            r.name[i] = name[i];
        }
    }
    r.base_phys = base;
    r.capacity_bytes = cap;
    r.owner = owner;
    r.readers_mask = readers;
    r.writers_mask = writers;
    r.lifetime = life;
    r.sync_mode = sync;
    r.validation_rule = val;
    return r;
}

static void test_valid_claims_and_capabilities(void)
{
    struct shakti_mem_map map;
    struct shakti_mem_owner_table table;
    struct shakti_mem_owner_region spec;
    struct shakti_mem_owner_region found;
    struct shakti_diag_buf buf;
    char backing[128];

    setup_sample_map(&map);
    CHECK(shakti_mem_owner_init(&table) == 1, "init ownership table");

    /* 1. Kernel static image (read-only to Shakti/Shell, no writers at runtime) */
    spec = make_spec("kernel_image", 0x00100000ULL, 0x00010000ULL,
                     SHAKTI_ACTOR_KERNEL,
                     SHAKTI_ACTOR_KERNEL | SHAKTI_ACTOR_SHAKTI,
                     SHAKTI_ACTOR_NONE,
                     SHAKTI_LIFE_BOOT_STATIC,
                     SHAKTI_SYNC_NONE_RO,
                     SHAKTI_VAL_STATIC_RO);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_OK, "claim kernel_image OK");

    /* 2. Kernel-owned read-only observation region for Shakti */
    spec = make_spec("obs_diag_ring", 0x00200000ULL, 0x00004000ULL,
                     SHAKTI_ACTOR_KERNEL,
                     SHAKTI_ACTOR_KERNEL | SHAKTI_ACTOR_SHELL | SHAKTI_ACTOR_SHAKTI,
                     SHAKTI_ACTOR_KERNEL,
                     SHAKTI_LIFE_BOOT_STATIC,
                     SHAKTI_SYNC_SEQ_LOCK,
                     SHAKTI_VAL_BOUNDED_TEXT);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_OK, "claim obs_diag_ring OK");

    /* 3. Bounded message channel where Shakti may write requests */
    spec = make_spec("shakti_cmd_chan", 0x00210000ULL, 0x00004000ULL,
                     SHAKTI_ACTOR_KERNEL,
                     SHAKTI_ACTOR_KERNEL | SHAKTI_ACTOR_SHAKTI,
                     SHAKTI_ACTOR_SHAKTI,
                     SHAKTI_LIFE_BOUNDED_MSG,
                     SHAKTI_SYNC_RING_HEAD,
                     SHAKTI_VAL_BOUNDED_TEXT);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_OK, "claim shakti_cmd_chan OK");

    /* Verify capability checks */
    CHECK(shakti_mem_owner_find(&table, "obs_diag_ring", &found) == 1, "find obs_diag_ring");
    CHECK(shakti_mem_owner_can_read(&table, "obs_diag_ring", SHAKTI_ACTOR_SHAKTI) == 1,
          "Shakti can read obs_diag_ring");
    CHECK(shakti_mem_owner_can_write(&table, "obs_diag_ring", SHAKTI_ACTOR_SHAKTI) == 0,
          "Shakti cannot write obs_diag_ring");
    CHECK(shakti_mem_owner_can_write(&table, "shakti_cmd_chan", SHAKTI_ACTOR_SHAKTI) == 1,
          "Shakti can write bounded msg channel");
    CHECK(shakti_mem_owner_can_read(&table, "obs_diag_ring", SHAKTI_ACTOR_KERNEL | SHAKTI_ACTOR_SHAKTI) == 0,
          "multi-bit actor query rejected");

    CHECK(shakti_diag_init(&buf, backing, sizeof(backing)) == 1, "init summary buf");
    CHECK(shakti_mem_owner_format_summary(&table, &buf) == 1, "format summary");
    CHECK(strcmp(buf.data,
          "MEM_OWNER: cap=32 used=3 claimed=0x0000000000018000 rejected=0\r\n") == 0,
          "exact plain-text MEM_OWNER summary");
}

static void test_adversarial_rejections(void)
{
    struct shakti_mem_map map;
    struct shakti_mem_owner_table table;
    struct shakti_mem_owner_region spec;

    setup_sample_map(&map);
    CHECK(shakti_mem_owner_init(&table) == 1, "init table");

    /* Baseline valid region [0x00100000, 0x00110000) */
    spec = make_spec("kernel_image", 0x00100000ULL, 0x00010000ULL,
                     SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_NONE,
                     SHAKTI_LIFE_BOOT_STATIC, SHAKTI_SYNC_NONE_RO, SHAKTI_VAL_STATIC_RO);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_OK, "baseline region");

    /* 1. Empty name */
    spec.name[0] = '\0';
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_NAME, "empty name rejected");

    /* 2. Unterminated 32-byte name */
    memset(spec.name, 'X', SHAKTI_REGION_NAME_CAP);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_NAME,
          "unterminated 32-byte name rejected");

    /* 3. Duplicate name */
    spec = make_spec("kernel_image", 0x00300000ULL, 0x00001000ULL,
                     SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_NONE,
                     SHAKTI_LIFE_BOOT_STATIC, SHAKTI_SYNC_NONE_RO, SHAKTI_VAL_STATIC_RO);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_DUPLICATE_NAME,
          "duplicate name rejected");

    /* 4. Unaligned base */
    spec = make_spec("bad_align", 0x00300100ULL, 0x00001000ULL,
                     SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_NONE,
                     SHAKTI_LIFE_BOOT_STATIC, SHAKTI_SYNC_NONE_RO, SHAKTI_VAL_STATIC_RO);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_ALIGNMENT,
          "unaligned base rejected");

    /* 5. Zero capacity */
    spec.base_phys = 0x00300000ULL;
    spec.capacity_bytes = 0ULL;
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_ALIGNMENT,
          "zero capacity rejected");

    /* 6. 64-bit address wraparound */
    spec.base_phys = 0xFFFFFFFFFFFFF000ULL;
    spec.capacity_bytes = 0x00002000ULL;
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_OVERFLOW,
          "64-bit wraparound rejected");

    /* 7. Reserved BIOS hole claim */
    spec = make_spec("bios_hole", 0x000A0000ULL, 0x00004000ULL,
                     SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_NONE,
                     SHAKTI_LIFE_BOOT_STATIC, SHAKTI_SYNC_NONE_RO, SHAKTI_VAL_STATIC_RO);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_NOT_AVAILABLE,
          "reserved BIOS memory claim rejected");

    /* 8. Overlapping physical region [0x00108000, 0x00118000) */
    spec = make_spec("overlap_reg", 0x00108000ULL, 0x00010000ULL,
                     SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_NONE,
                     SHAKTI_LIFE_BOOT_STATIC, SHAKTI_SYNC_NONE_RO, SHAKTI_VAL_STATIC_RO);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_OVERLAP,
          "overlapping physical region rejected");

    /* 9. Policy violation: Shakti given write access to kernel static observation region */
    spec = make_spec("bad_write_obs", 0x00400000ULL, 0x00004000ULL,
                     SHAKTI_ACTOR_KERNEL,
                     SHAKTI_ACTOR_KERNEL | SHAKTI_ACTOR_SHAKTI,
                     SHAKTI_ACTOR_SHAKTI,
                     SHAKTI_LIFE_BOOT_STATIC,
                     SHAKTI_SYNC_SEQ_LOCK,
                     SHAKTI_VAL_BOUNDED_TEXT);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_POLICY,
          "non-channel external writer on kernel region rejected");

    /* 10. Policy violation: NONE_RO with any writer */
    spec = make_spec("bad_ro_writer", 0x00400000ULL, 0x00004000ULL,
                     SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_KERNEL,
                     SHAKTI_LIFE_BOOT_STATIC, SHAKTI_SYNC_NONE_RO, SHAKTI_VAL_STATIC_RO);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_POLICY,
          "NONE_RO with writer rejected");

    CHECK(table.count == 1U && table.rejected_claims == 10ULL,
          "exact count=1 and rejected_claims=10 after adversarial checks");
}

static void test_capacity_exhaustion(void)
{
    struct shakti_mem_map map;
    struct shakti_mem_owner_table table;
    struct shakti_mem_owner_region spec;
    uint32_t i;
    char name[SHAKTI_REGION_NAME_CAP];

    setup_sample_map(&map);
    CHECK(shakti_mem_owner_init(&table) == 1, "init table");

    for (i = 0U; i < SHAKTI_MEM_OWNER_MAX_REGIONS; i++) {
        snprintf(name, sizeof(name), "reg_%u", i);
        spec = make_spec(name, 0x00200000ULL + (uint64_t)i * 0x2000ULL, 0x1000ULL,
                         SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_NONE,
                         SHAKTI_LIFE_BOOT_STATIC, SHAKTI_SYNC_NONE_RO, SHAKTI_VAL_STATIC_RO);
        CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_OK, "fill slot");
    }

    spec = make_spec("reg_overflow", 0x00500000ULL, 0x1000ULL,
                     SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_KERNEL, SHAKTI_ACTOR_NONE,
                     SHAKTI_LIFE_BOOT_STATIC, SHAKTI_SYNC_NONE_RO, SHAKTI_VAL_STATIC_RO);
    CHECK(shakti_mem_owner_claim(&table, &map, &spec) == SHAKTI_OWN_ERR_CAPACITY,
          "33rd region rejected with ERR_CAPACITY");
    CHECK(table.count == SHAKTI_MEM_OWNER_MAX_REGIONS && table.rejected_claims == 1ULL,
          "capacity exhaustion recorded cleanly");
}

int main(void)
{
    test_valid_claims_and_capabilities();
    test_adversarial_rejections();
    test_capacity_exhaustion();

    printf("TEST_MEM_OWNER: run=%d failed=%d status=%s\n",
           g_tests_run, g_tests_failed, (g_tests_failed == 0) ? "PASS" : "FAIL");
    return (g_tests_failed == 0) ? 0 : 1;
}
