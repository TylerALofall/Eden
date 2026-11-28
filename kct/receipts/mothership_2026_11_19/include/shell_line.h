#ifndef SHAKTI_SHELL_LINE_H
#define SHAKTI_SHELL_LINE_H

#include <stddef.h>
#include <stdint.h>
#include "diag_fmt.h"
#include "diag_ring.h"
#include "mem_map.h"
#include "mem_owner.h"
#include "tick_clock.h"

/*
 * Milestone 3 Task 1 (M3-T1):
 * Line-oriented, screen-reader-friendly command parser and read-only
 * observation dispatcher.
 */

#define SHAKTI_SHELL_MAX_LINE  128U
#define SHAKTI_SHELL_MAX_ARGS  4U
#define SHAKTI_SHELL_TOKEN_CAP 32U

/* Explicit status codes */
#define SHAKTI_SHELL_OK                 0
#define SHAKTI_SHELL_ERR_NULL           1
#define SHAKTI_SHELL_ERR_EMPTY          2
#define SHAKTI_SHELL_ERR_LINE_TOO_LONG  3
#define SHAKTI_SHELL_ERR_TOKEN_TOO_LONG 4
#define SHAKTI_SHELL_ERR_TOO_MANY_ARGS  5
#define SHAKTI_SHELL_ERR_UNKNOWN_CMD    6
#define SHAKTI_SHELL_ERR_BAD_ARG        7
#define SHAKTI_SHELL_ERR_NOT_FOUND      8
#define SHAKTI_SHELL_ERR_OUTPUT_TRUNC   9

struct shakti_shell_cmd {
    size_t argc;
    char   argv[SHAKTI_SHELL_MAX_ARGS][SHAKTI_SHELL_TOKEN_CAP];
};

/*
 * Read-only observation context passed to the shell dispatcher.
 * All pointers are const: visibility never grants write access to kernel state.
 */
struct shakti_shell_obs_ctx {
    const struct shakti_diag_ring       *diag_ring;
    const struct shakti_mem_owner_table *owner_table;
    const struct shakti_tick_clock      *tick_clock;
    const struct shakti_event_log       *event_log;
    const struct shakti_mem_map         *mem_map;
};

/*
 * Parses a bounded line (terminated by '\0', '\r', or '\n' within max_len).
 * Returns SHAKTI_SHELL_OK (0) on success, or SHAKTI_SHELL_ERR_* on failure.
 */
int shakti_shell_parse_line(
    const char *line,
    size_t max_len,
    struct shakti_shell_cmd *out_cmd
);

/*
 * Parses and executes a line command against the read-only observation context,
 * formatting consistent plain-text ("OK:" / "ERR:") output into `out`.
 * Returns SHAKTI_SHELL_OK (0) on success, or SHAKTI_SHELL_ERR_* on error.
 */
int shakti_shell_exec(
    const struct shakti_shell_obs_ctx *ctx,
    const char *line,
    size_t max_len,
    struct shakti_diag_buf *out
);

#endif /* SHAKTI_SHELL_LINE_H */
