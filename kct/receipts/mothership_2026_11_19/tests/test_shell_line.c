#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include "shell_line.h"

static int g_tests_run = 0;
static int g_tests_failed = 0;

#define CHECK(cond, msg) do { \
    g_tests_run++; \
    if (!(cond)) { \
        g_tests_failed++; \
        fprintf(stderr, "FAIL [%s:%d]: %s\n", __FILE__, __LINE__, (msg)); \
    } \
} while (0)

static void init_test_obs(
    struct shakti_diag_ring *ring,
    struct shakti_mem_map *map,
    struct shakti_mem_owner_table *owner,
    struct shakti_tick_clock *clk,
    struct shakti_event_log *log,
    struct shakti_shell_obs_ctx *ctx
)
{
    struct shakti_tick t;
    struct shakti_mem_owner_region reg;

    shakti_diag_ring_init(ring);
    shakti_tick_clock_init(clk);
    shakti_event_log_init(log);

    shakti_tick_next(clk, 0, 0, &t);
    shakti_event_log_record(log, &t, SHAKTI_EVT_BOOT_HANDOFF, 1ULL);
    shakti_diag_ring_push(ring, SHAKTI_DIAG_LVL_INFO, t.logical_seq, "boot_ok");

    memset(map, 0, sizeof(*map));
    map->count = 1U;
    map->entries[0].base_phys = 0x00100000ULL;
    map->entries[0].length = 0x01000000ULL;
    map->entries[0].end_phys_excl = 0x01100000ULL;
    map->entries[0].type = SHAKTI_MMAP_TYPE_AVAILABLE;
    map->total_available_bytes = 0x01000000ULL;

    shakti_mem_owner_init(owner);
    memset(&reg, 0, sizeof(reg));
    strcpy(reg.name, "kernel_image");
    reg.base_phys = 0x00100000ULL;
    reg.capacity_bytes = 0x00010000ULL;
    reg.owner = SHAKTI_ACTOR_KERNEL;
    reg.readers_mask = SHAKTI_ACTOR_KERNEL | SHAKTI_ACTOR_SHELL;
    reg.writers_mask = SHAKTI_ACTOR_NONE;
    reg.lifetime = SHAKTI_LIFE_BOOT_STATIC;
    reg.sync_mode = SHAKTI_SYNC_NONE_RO;
    reg.validation_rule = SHAKTI_VAL_STATIC_RO;
    shakti_mem_owner_claim(owner, map, &reg);

    ctx->diag_ring = ring;
    ctx->owner_table = owner;
    ctx->tick_clock = clk;
    ctx->event_log = log;
    ctx->mem_map = map;
}

static void test_parser_adversarial_bounds(void)
{
    struct shakti_shell_cmd cmd;
    char raw_spaces[200];
    char raw_no_nul[200];
    char long_tok[64];

    CHECK(shakti_shell_parse_line(NULL, 16U, &cmd) == SHAKTI_SHELL_ERR_NULL, "NULL line rejected");
    CHECK(shakti_shell_parse_line("help", 16U, NULL) == SHAKTI_SHELL_ERR_NULL, "NULL cmd rejected");
    CHECK(shakti_shell_parse_line("   \t \r\n", 16U, &cmd) == SHAKTI_SHELL_ERR_EMPTY,
          "whitespace-only line rejected as EMPTY");

    /* Unterminated 200-byte space line must return ERR_LINE_TOO_LONG */
    memset(raw_spaces, ' ', sizeof(raw_spaces));
    CHECK(shakti_shell_parse_line(raw_spaces, sizeof(raw_spaces), &cmd) == SHAKTI_SHELL_ERR_LINE_TOO_LONG,
          "unterminated space line rejected as ERR_LINE_TOO_LONG");

    /* Unterminated 200-byte word must return ERR_TOKEN_TOO_LONG */
    memset(raw_no_nul, 'a', sizeof(raw_no_nul));
    CHECK(shakti_shell_parse_line(raw_no_nul, sizeof(raw_no_nul), &cmd) == SHAKTI_SHELL_ERR_TOKEN_TOO_LONG,
          "unterminated long word rejected as ERR_TOKEN_TOO_LONG");

    /* Token >= 32 bytes */
    memset(long_tok, 'x', 40U);
    long_tok[40] = '\0';
    CHECK(shakti_shell_parse_line(long_tok, sizeof(long_tok), &cmd) == SHAKTI_SHELL_ERR_TOKEN_TOO_LONG,
          "oversized token rejected");

    /* > 4 arguments */
    CHECK(shakti_shell_parse_line("a b c d e\n", 32U, &cmd) == SHAKTI_SHELL_ERR_TOO_MANY_ARGS,
          "5 tokens rejected (> max 4)");

    /* Valid 2-token command with extra whitespace and CRLF */
    CHECK(shakti_shell_parse_line("  region   kernel_image \r\n", 64U, &cmd) == SHAKTI_SHELL_OK,
          "valid 2-arg command parsed");
    CHECK(cmd.argc == 2U && strcmp(cmd.argv[0], "region") == 0 && strcmp(cmd.argv[1], "kernel_image") == 0,
          "exact parsed tokens");
}

static void test_exec_commands_and_errors(void)
{
    struct shakti_diag_ring ring;
    struct shakti_mem_map map;
    struct shakti_mem_owner_table owner;
    struct shakti_tick_clock clk;
    struct shakti_event_log log;
    struct shakti_shell_obs_ctx ctx;
    struct shakti_diag_buf out;
    char backing[512];
    char small_backing[20];

    init_test_obs(&ring, &map, &owner, &clk, &log, &ctx);

    /* 1. help */
    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "help\n", 32U, &out) == SHAKTI_SHELL_OK, "help OK");
    CHECK(strncmp(out.data, "OK: commands:", 13U) == 0, "help starts with OK:");

    /* 2. status */
    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "status", 32U, &out) == SHAKTI_SHELL_OK, "status OK");
    CHECK(strstr(out.data, "DIAG_RING:") != NULL &&
          strstr(out.data, "MEM_OWNER:") != NULL &&
          strstr(out.data, "TICK_CLOCK:") != NULL,
          "status includes all 3 observation summaries");

    /* 3. region lookup hit and miss */
    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "region kernel_image", 32U, &out) == SHAKTI_SHELL_OK, "region hit OK");
    CHECK(strstr(out.data, "REGION: name=kernel_image base=0x0000000000100000 cap=0x0000000000010000") != NULL,
          "exact region contract output");

    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "region missing_reg", 32U, &out) == SHAKTI_SHELL_ERR_NOT_FOUND,
          "missing region returns ERR_NOT_FOUND");
    CHECK(strcmp(out.data, "ERR: region not found\r\n") == 0, "consistent ERR: prefix");

    /* 4. diag invalid count and valid count */
    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "diag 0", 32U, &out) == SHAKTI_SHELL_ERR_BAD_ARG, "diag 0 rejected");
    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "diag 99", 32U, &out) == SHAKTI_SHELL_ERR_BAD_ARG, "diag 99 rejected");
    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "diag abc", 32U, &out) == SHAKTI_SHELL_ERR_BAD_ARG, "diag abc rejected");
    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "diag 1", 32U, &out) == SHAKTI_SHELL_OK, "diag 1 OK");
    CHECK(strstr(out.data, "DIAG: seq=1 tick=1 level=INFO msg=boot_ok") != NULL, "diag 1 shows record");

    /* 5. mem and clock */
    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "mem", 32U, &out) == SHAKTI_SHELL_OK, "mem OK");
    CHECK(strstr(out.data, "MEM_MAP: regions=1") != NULL, "mem includes MEM_MAP");

    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "clock", 32U, &out) == SHAKTI_SHELL_OK, "clock OK");
    CHECK(strstr(out.data, "TICK_CLOCK: seq=1") != NULL, "clock includes TICK_CLOCK");

    /* 6. Unknown command */
    shakti_diag_init(&out, backing, sizeof(backing));
    CHECK(shakti_shell_exec(&ctx, "reboot", 32U, &out) == SHAKTI_SHELL_ERR_UNKNOWN_CMD, "unknown cmd rejected");
    CHECK(strcmp(out.data, "ERR: unknown command 'reboot'; try 'help'\r\n") == 0, "consistent unknown cmd error");

    /* 7. Output buffer truncation */
    shakti_diag_init(&out, small_backing, sizeof(small_backing));
    CHECK(shakti_shell_exec(&ctx, "help", 32U, &out) == SHAKTI_SHELL_ERR_OUTPUT_TRUNC,
          "small output buffer returns ERR_OUTPUT_TRUNC");
    CHECK(out.truncated == 1 && small_backing[19] == '\0', "small output buffer NUL terminated");
}

int main(void)
{
    test_parser_adversarial_bounds();
    test_exec_commands_and_errors();

    printf("TEST_SHELL_LINE: run=%d failed=%d status=%s\n",
           g_tests_run, g_tests_failed, (g_tests_failed == 0) ? "PASS" : "FAIL");
    return (g_tests_failed == 0) ? 0 : 1;
}
