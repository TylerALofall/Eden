#include "shell_line.h"

static int is_ws(char c)
{
    return (c == ' ' || c == '\t' || c == '\r' || c == '\n') ? 1 : 0;
}

static int str_eq(const char *a, const char *b)
{
    size_t i;
    for (i = 0U; i < SHAKTI_SHELL_TOKEN_CAP; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
        if (a[i] == '\0') {
            return 1;
        }
    }
    return 0;
}

static int parse_u32_strict(const char *s, uint32_t *out_val)
{
    uint64_t acc = 0ULL;
    size_t i = 0U;
    if (s == NULL || s[0] == '\0' || out_val == NULL) {
        return 0;
    }
    while (s[i] != '\0') {
        if (s[i] < '0' || s[i] > '9' || i >= 10U) {
            return 0;
        }
        acc = acc * 10ULL + (uint64_t)(s[i] - '0');
        if (acc > 0xFFFFFFFFULL) {
            return 0;
        }
        i++;
    }
    *out_val = (uint32_t)acc;
    return 1;
}

int shakti_shell_parse_line(
    const char *line,
    size_t max_len,
    struct shakti_shell_cmd *out_cmd
)
{
    size_t i;
    size_t j;
    size_t scan_limit;
    int found_term = 0;

    if (line == NULL || out_cmd == NULL) {
        return SHAKTI_SHELL_ERR_NULL;
    }

    out_cmd->argc = 0U;
    for (i = 0U; i < SHAKTI_SHELL_MAX_ARGS; i++) {
        for (j = 0U; j < SHAKTI_SHELL_TOKEN_CAP; j++) {
            out_cmd->argv[i][j] = '\0';
        }
    }

    scan_limit = (max_len < SHAKTI_SHELL_MAX_LINE) ? max_len : SHAKTI_SHELL_MAX_LINE;
    i = 0U;

    while (i < scan_limit) {
        size_t tok_len = 0U;

        if (line[i] == '\0' || line[i] == '\n' || line[i] == '\r') {
            found_term = 1;
            break;
        }

        while (i < scan_limit && (line[i] == ' ' || line[i] == '\t')) {
            i++;
        }

        if (i >= scan_limit) {
            break;
        }
        if (line[i] == '\0' || line[i] == '\n' || line[i] == '\r') {
            found_term = 1;
            break;
        }

        if (out_cmd->argc >= SHAKTI_SHELL_MAX_ARGS) {
            return SHAKTI_SHELL_ERR_TOO_MANY_ARGS;
        }

        while (i < scan_limit && !is_ws(line[i]) && line[i] != '\0') {
            if (tok_len >= SHAKTI_SHELL_TOKEN_CAP - 1U) {
                return SHAKTI_SHELL_ERR_TOKEN_TOO_LONG;
            }
            out_cmd->argv[out_cmd->argc][tok_len] = line[i];
            tok_len++;
            i++;
        }
        out_cmd->argv[out_cmd->argc][tok_len] = '\0';
        out_cmd->argc++;
    }

    if (!found_term && i == scan_limit) {
        /* Input exceeded scan_limit without hitting NUL or newline */
        return SHAKTI_SHELL_ERR_LINE_TOO_LONG;
    }

    if (out_cmd->argc == 0U) {
        return SHAKTI_SHELL_ERR_EMPTY;
    }

    return SHAKTI_SHELL_OK;
}

static int cmd_help(struct shakti_diag_buf *out)
{
    int ok = 1;
    if (!shakti_diag_puts_bounded(out, "OK: commands: help | status | diag [n] | mem | region <name> | clock\r\n", 71U)) {
        ok = 0;
    }
    return (ok && !out->truncated) ? SHAKTI_SHELL_OK : SHAKTI_SHELL_ERR_OUTPUT_TRUNC;
}

static int cmd_status(const struct shakti_shell_obs_ctx *ctx, struct shakti_diag_buf *out)
{
    int ok = 1;
    if (!shakti_diag_puts_bounded(out, "OK: status\r\n", 12U)) { ok = 0; }
    if (ctx->diag_ring != NULL) {
        if (!shakti_diag_ring_format_status(ctx->diag_ring, out)) { ok = 0; }
    }
    if (ctx->owner_table != NULL) {
        if (!shakti_mem_owner_format_summary(ctx->owner_table, out)) { ok = 0; }
    }
    if (ctx->tick_clock != NULL && ctx->event_log != NULL) {
        if (!shakti_tick_format_status(ctx->tick_clock, ctx->event_log, out)) { ok = 0; }
    }
    return (ok && !out->truncated) ? SHAKTI_SHELL_OK : SHAKTI_SHELL_ERR_OUTPUT_TRUNC;
}

static int cmd_diag(
    const struct shakti_shell_obs_ctx *ctx,
    const struct shakti_shell_cmd *cmd,
    struct shakti_diag_buf *out
)
{
    uint32_t limit = 5U;
    size_t start_idx;
    size_t i;
    int ok = 1;

    if (cmd->argc > 2U) {
        (void)shakti_diag_puts_bounded(out, "ERR: usage: diag [count]\r\n", 26U);
        return SHAKTI_SHELL_ERR_BAD_ARG;
    }
    if (cmd->argc == 2U) {
        if (!parse_u32_strict(cmd->argv[1], &limit) || limit == 0U || limit > SHAKTI_DIAG_RING_SLOTS) {
            (void)shakti_diag_puts_bounded(out, "ERR: invalid diag count (1..32)\r\n", 33U);
            return SHAKTI_SHELL_ERR_BAD_ARG;
        }
    }
    if (ctx->diag_ring == NULL) {
        (void)shakti_diag_puts_bounded(out, "ERR: diag_ring unavailable\r\n", 28U);
        return SHAKTI_SHELL_ERR_NOT_FOUND;
    }

    if (!shakti_diag_ring_format_status(ctx->diag_ring, out)) { ok = 0; }
    start_idx = (ctx->diag_ring->count > (size_t)limit)
                ? (ctx->diag_ring->count - (size_t)limit)
                : 0U;

    for (i = start_idx; i < ctx->diag_ring->count; i++) {
        struct shakti_diag_record rec;
        if (shakti_diag_ring_get(ctx->diag_ring, i, &rec)) {
            if (!shakti_diag_ring_format_record(&rec, out)) {
                ok = 0;
            }
        }
    }
    return (ok && !out->truncated) ? SHAKTI_SHELL_OK : SHAKTI_SHELL_ERR_OUTPUT_TRUNC;
}

static int cmd_mem(const struct shakti_shell_obs_ctx *ctx, struct shakti_diag_buf *out)
{
    int ok = 1;
    if (ctx->mem_map != NULL) {
        if (!shakti_diag_puts_bounded(out, "MEM_MAP: regions=", 17U)) { ok = 0; }
        if (!shakti_diag_put_u64(out, (uint64_t)ctx->mem_map->count)) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, " avail=", 7U)) { ok = 0; }
        if (!shakti_diag_put_hex64(out, ctx->mem_map->total_available_bytes)) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, " rsvd=", 6U)) { ok = 0; }
        if (!shakti_diag_put_hex64(out, ctx->mem_map->total_reserved_bytes)) { ok = 0; }
        if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }
    }
    if (ctx->owner_table != NULL) {
        if (!shakti_mem_owner_format_summary(ctx->owner_table, out)) { ok = 0; }
    }
    return (ok && !out->truncated) ? SHAKTI_SHELL_OK : SHAKTI_SHELL_ERR_OUTPUT_TRUNC;
}

static int cmd_region(
    const struct shakti_shell_obs_ctx *ctx,
    const struct shakti_shell_cmd *cmd,
    struct shakti_diag_buf *out
)
{
    struct shakti_mem_owner_region reg;
    int ok = 1;

    if (cmd->argc != 2U) {
        (void)shakti_diag_puts_bounded(out, "ERR: usage: region <name>\r\n", 27U);
        return SHAKTI_SHELL_ERR_BAD_ARG;
    }
    if (ctx->owner_table == NULL || !shakti_mem_owner_find(ctx->owner_table, cmd->argv[1], &reg)) {
        (void)shakti_diag_puts_bounded(out, "ERR: region not found\r\n", 23U);
        return SHAKTI_SHELL_ERR_NOT_FOUND;
    }

    if (!shakti_diag_puts_bounded(out, "REGION: name=", 13U)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, reg.name, SHAKTI_REGION_NAME_CAP)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " base=", 6U)) { ok = 0; }
    if (!shakti_diag_put_hex64(out, reg.base_phys)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " cap=", 5U)) { ok = 0; }
    if (!shakti_diag_put_hex64(out, reg.capacity_bytes)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " owner=", 7U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)reg.owner)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " rd=", 4U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)reg.readers_mask)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, " wr=", 4U)) { ok = 0; }
    if (!shakti_diag_put_u64(out, (uint64_t)reg.writers_mask)) { ok = 0; }
    if (!shakti_diag_puts_bounded(out, "\r\n", 2U)) { ok = 0; }

    return (ok && !out->truncated) ? SHAKTI_SHELL_OK : SHAKTI_SHELL_ERR_OUTPUT_TRUNC;
}

static int cmd_clock(const struct shakti_shell_obs_ctx *ctx, struct shakti_diag_buf *out)
{
    if (ctx->tick_clock == NULL || ctx->event_log == NULL) {
        (void)shakti_diag_puts_bounded(out, "ERR: clock unavailable\r\n", 24U);
        return SHAKTI_SHELL_ERR_NOT_FOUND;
    }
    return shakti_tick_format_status(ctx->tick_clock, ctx->event_log, out)
           ? SHAKTI_SHELL_OK
           : SHAKTI_SHELL_ERR_OUTPUT_TRUNC;
}

int shakti_shell_exec(
    const struct shakti_shell_obs_ctx *ctx,
    const char *line,
    size_t max_len,
    struct shakti_diag_buf *out
)
{
    struct shakti_shell_cmd cmd;
    int rc;

    if (ctx == NULL || out == NULL) {
        return SHAKTI_SHELL_ERR_NULL;
    }

    rc = shakti_shell_parse_line(line, max_len, &cmd);
    if (rc != SHAKTI_SHELL_OK) {
        if (rc == SHAKTI_SHELL_ERR_EMPTY) {
            (void)shakti_diag_puts_bounded(out, "ERR: empty command\r\n", 20U);
        } else if (rc == SHAKTI_SHELL_ERR_LINE_TOO_LONG) {
            (void)shakti_diag_puts_bounded(out, "ERR: line too long\r\n", 20U);
        } else if (rc == SHAKTI_SHELL_ERR_TOKEN_TOO_LONG) {
            (void)shakti_diag_puts_bounded(out, "ERR: token too long\r\n", 21U);
        } else if (rc == SHAKTI_SHELL_ERR_TOO_MANY_ARGS) {
            (void)shakti_diag_puts_bounded(out, "ERR: too many arguments\r\n", 25U);
        } else {
            (void)shakti_diag_puts_bounded(out, "ERR: invalid command input\r\n", 28U);
        }
        return rc;
    }

    if (str_eq(cmd.argv[0], "help")) {
        if (cmd.argc != 1U) {
            (void)shakti_diag_puts_bounded(out, "ERR: help takes no arguments\r\n", 30U);
            return SHAKTI_SHELL_ERR_BAD_ARG;
        }
        return cmd_help(out);
    }
    if (str_eq(cmd.argv[0], "status")) {
        if (cmd.argc != 1U) {
            (void)shakti_diag_puts_bounded(out, "ERR: status takes no arguments\r\n", 32U);
            return SHAKTI_SHELL_ERR_BAD_ARG;
        }
        return cmd_status(ctx, out);
    }
    if (str_eq(cmd.argv[0], "diag")) {
        return cmd_diag(ctx, &cmd, out);
    }
    if (str_eq(cmd.argv[0], "mem")) {
        if (cmd.argc != 1U) {
            (void)shakti_diag_puts_bounded(out, "ERR: mem takes no arguments\r\n", 29U);
            return SHAKTI_SHELL_ERR_BAD_ARG;
        }
        return cmd_mem(ctx, out);
    }
    if (str_eq(cmd.argv[0], "region")) {
        return cmd_region(ctx, &cmd, out);
    }
    if (str_eq(cmd.argv[0], "clock")) {
        if (cmd.argc != 1U) {
            (void)shakti_diag_puts_bounded(out, "ERR: clock takes no arguments\r\n", 31U);
            return SHAKTI_SHELL_ERR_BAD_ARG;
        }
        return cmd_clock(ctx, out);
    }

    (void)shakti_diag_puts_bounded(out, "ERR: unknown command '", 22U);
    (void)shakti_diag_puts_bounded(out, cmd.argv[0], SHAKTI_SHELL_TOKEN_CAP);
    (void)shakti_diag_puts_bounded(out, "'; try 'help'\r\n", 15U);
    return SHAKTI_SHELL_ERR_UNKNOWN_CMD;
}
