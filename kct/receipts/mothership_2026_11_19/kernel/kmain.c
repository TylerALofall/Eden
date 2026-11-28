#include "kernel.h"
#include "serial.h"
#include "diag_fmt.h"
#include "diag_ring.h"
#include "mem_map.h"
#include "mem_owner.h"
#include "tick_clock.h"
#include "exceptions.h"
#include "shell_line.h"
#include "file_quarantine.h"
#include "shakti_mothership.h"

#define SHAKTI_PANIC_BUF_CAP   256U
#define SHAKTI_BOOT_BANNER_CAP 512U

static struct shakti_mem_map          g_boot_mem_map;
static struct shakti_diag_ring        g_diag_ring;
static struct shakti_mem_owner_table  g_owner_table;
static struct shakti_tick_clock       g_tick_clock;
static struct shakti_event_log        g_event_log;
static struct shakti_quarantine_store g_quarantine;
static struct shakti_mothership       g_mothership;

static uint64_t next_boot_event(uint32_t event_kind, uint64_t payload_u64)
{
    struct shakti_tick tick;
    if (shakti_tick_next(&g_tick_clock, 0, 0, &tick) == SHAKTI_TICK_OK) {
        (void)shakti_event_log_record(&g_event_log, &tick, event_kind, payload_u64);
        return tick.logical_seq;
    }
    return 0ULL;
}

void shakti_exc_dispatch(const struct shakti_exc_frame *frame, uint64_t cr2)
{
    char backing[SHAKTI_PANIC_BUF_CAP];
    struct shakti_diag_buf buf;

    if (shakti_diag_init(&buf, backing, sizeof(backing))) {
        (void)shakti_exc_format_record(frame, cr2, &buf);
        (void)shakti_diag_ring_push(&g_diag_ring, SHAKTI_DIAG_LVL_PANIC, 0ULL, buf.data);
        (void)shakti_serial_write_bounded(buf.data, buf.len);
    } else {
        (void)shakti_serial_write_bounded("EXC: diag_init failed\r\n", 23U);
    }

    arch_panic_halt();
}

void kpanic(const char *file, uint32_t line, uint64_t code, const char *reason)
{
    char backing[SHAKTI_PANIC_BUF_CAP];
    struct shakti_diag_buf buf;

    (void)shakti_diag_ring_push(&g_diag_ring, SHAKTI_DIAG_LVL_PANIC, 0ULL, reason);

    if (shakti_diag_init(&buf, backing, sizeof(backing))) {
        (void)shakti_diag_format_panic(&buf, file, line, code, reason);
        (void)shakti_serial_write_bounded(buf.data, buf.len);
    } else {
        (void)shakti_serial_write_bounded("PANIC: diag_init failed\r\n", 25U);
    }

    arch_panic_halt();
}

static void register_kernel_ownership(const struct shakti_boot_info *info)
{
    struct shakti_mem_owner_region kreg;
    size_t i;
    static const char kname[] = "kernel_image";
    int rc;

    (void)shakti_mem_owner_init(&g_owner_table);

    for (i = 0U; i < SHAKTI_REGION_NAME_CAP; i++) {
        kreg.name[i] = (i < sizeof(kname)) ? kname[i] : '\0';
    }
    kreg.base_phys = info->kernel_phys_start;
    kreg.capacity_bytes = info->kernel_phys_end - info->kernel_phys_start;
    kreg.end_phys_excl = info->kernel_phys_end;
    kreg.owner = SHAKTI_ACTOR_KERNEL;
    kreg.readers_mask = SHAKTI_ACTOR_KERNEL | SHAKTI_ACTOR_SHELL;
    kreg.writers_mask = SHAKTI_ACTOR_NONE;
    kreg.lifetime = SHAKTI_LIFE_BOOT_STATIC;
    kreg.sync_mode = SHAKTI_SYNC_NONE_RO;
    kreg.validation_rule = SHAKTI_VAL_STATIC_RO;

    rc = shakti_mem_owner_claim(&g_owner_table, &g_boot_mem_map, &kreg);
    if (rc != SHAKTI_OWN_OK) {
        SHAKTI_PANIC((uint64_t)rc, "kernel_image ownership claim failed");
    }
    (void)shakti_diag_ring_push(
        &g_diag_ring,
        SHAKTI_DIAG_LVL_INFO,
        next_boot_event(SHAKTI_EVT_MEM_OWNER, kreg.capacity_bytes),
        "mem_owner_kernel=OK"
    );
}

void kmain(const struct shakti_boot_info *info)
{
    char backing[SHAKTI_BOOT_BANNER_CAP];
    struct shakti_diag_buf buf;
    struct shakti_shell_obs_ctx obs_ctx;
    int serial_ok;
    int mmap_rc;

    (void)shakti_diag_ring_init(&g_diag_ring);
    (void)shakti_tick_clock_init(&g_tick_clock);
    (void)shakti_event_log_init(&g_event_log);
    (void)shakti_fq_init(&g_quarantine);

    serial_ok = shakti_serial_init();
    shakti_idt_init_and_load();

    (void)shakti_diag_ring_push(
        &g_diag_ring,
        serial_ok ? SHAKTI_DIAG_LVL_INFO : SHAKTI_DIAG_LVL_WARN,
        next_boot_event(SHAKTI_EVT_SERIAL_INIT, (uint64_t)serial_ok),
        serial_ok ? "serial_com1_init=OK" : "serial_com1_init=LOOPBACK_FAIL"
    );

    if (!shakti_boot_info_validate(info)) {
        SHAKTI_PANIC(0xB0070001ULL, "invalid shakti_boot_info handoff");
    }
    (void)shakti_diag_ring_push(
        &g_diag_ring,
        SHAKTI_DIAG_LVL_INFO,
        next_boot_event(SHAKTI_EVT_BOOT_HANDOFF, (uint64_t)info->loader_kind),
        "boot_info_validate=OK"
    );

#ifdef SHAKTI_DELIBERATE_PANIC_TEST
    SHAKTI_PANIC(0xDEAD0001ULL, "deliberate panic-and-halt verification test");
#endif

    if (info->loader_kind == SHAKTI_BOOT_LOADER_MULTIBOOT2) {
        const void *mb2_ptr = (const void *)(uintptr_t)info->boot_info_phys;
        mmap_rc = shakti_mem_map_parse_mb2(mb2_ptr, &g_boot_mem_map);
        if (mmap_rc != SHAKTI_MMAP_OK) {
            SHAKTI_PANIC((uint64_t)mmap_rc, "Multiboot2 memory map validation failed");
        }
        if (!shakti_mem_map_range_is_available(
                &g_boot_mem_map,
                info->kernel_phys_start,
                info->kernel_phys_end)) {
            SHAKTI_PANIC(0xB0070003ULL, "kernel physical range not in available RAM");
        }
        (void)shakti_diag_ring_push(
            &g_diag_ring,
            SHAKTI_DIAG_LVL_INFO,
            next_boot_event(SHAKTI_EVT_MEM_MAP, g_boot_mem_map.total_available_bytes),
            "mem_map_validate=OK"
        );
        register_kernel_ownership(info);
    }

    if (!shakti_diag_init(&buf, backing, sizeof(backing))) {
        SHAKTI_PANIC(0xB0070002ULL, "boot banner buffer init failed");
    }

    (void)shakti_diag_puts_bounded(&buf, "SHAKTI_HOME: boot=OK arch=x86_64 kernel_start=", 46U);
    (void)shakti_diag_put_hex64(&buf, info->kernel_phys_start);
    (void)shakti_diag_puts_bounded(&buf, " kernel_end=", 12U);
    (void)shakti_diag_put_hex64(&buf, info->kernel_phys_end);
    (void)shakti_diag_puts_bounded(&buf, " avail_ram=", 11U);
    (void)shakti_diag_put_hex64(&buf, g_boot_mem_map.total_available_bytes);
    (void)shakti_diag_puts_bounded(&buf, "\r\n", 2U);
    (void)shakti_serial_write_bounded(buf.data, buf.len);

    obs_ctx.diag_ring = &g_diag_ring;
    obs_ctx.owner_table = &g_owner_table;
    obs_ctx.tick_clock = &g_tick_clock;
    obs_ctx.event_log = &g_event_log;
    obs_ctx.mem_map = &g_boot_mem_map;

    if (shakti_diag_init(&buf, backing, sizeof(backing))) {
        (void)shakti_shell_exec(&obs_ctx, "status", 16U, &buf);
        (void)shakti_serial_write_bounded(buf.data, buf.len);
    }
    if (shakti_diag_init(&buf, backing, sizeof(backing))) {
        (void)shakti_fq_format_summary(&g_quarantine, &buf);
        (void)shakti_serial_write_bounded(buf.data, buf.len);
    }

    if (shakti_mothership_boot(&g_mothership, SHAKTI_GENESIS_KEY) == SHAKTI_MSHIP_OK) {
        if (shakti_diag_init(&buf, backing, sizeof(backing))) {
            (void)shakti_mothership_exec(&g_mothership, SHAKTI_GENESIS_KEY, "status", &buf);
            (void)shakti_serial_write_bounded(buf.data, buf.len);
        }
    } else {
        SHAKTI_PANIC(0xB0070004ULL, "mothership boot failed");
    }
    (void)shakti_serial_write_bounded("SHAKTI_HOME: status=READY halt=expected_m1\r\n", 44U);

    arch_panic_halt();
}
