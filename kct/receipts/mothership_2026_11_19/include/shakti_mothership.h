/*
 * include/shakti_mothership.h
 *
 * Shakti Unified Mothership Runtime: integrates the 1:64:32 Heartbeat Gate,
 * capability-keyed 9-Slot MCP, 110-Node XML Shape Matrix, 3D Spatial Arena,
 * M4-T2 Accessible Mini Editor, and live accessible command router into one
 * zero-heap, zero-float freestanding C99 system.
 */

#ifndef SHAKTI_MOTHERSHIP_H
#define SHAKTI_MOTHERSHIP_H

#include <stdint.h>
#include <stddef.h>
#include "diag_fmt.h"
#include "shakti_heartbeat.h"
#include "shakti_slots.h"
#include "shakti_matrix.h"
#include "shakti_arena.h"
#include "mini_ed.h"

#define SHAKTI_GENESIS_KEY       0x5A17EDE100000001ULL
#define SHAKTI_MSHIP_OK          0
#define SHAKTI_MSHIP_ERR_NULL    (-1)
#define SHAKTI_MSHIP_ERR_KEY     (-2)
#define SHAKTI_MSHIP_ERR_CMD     (-3)
#define SHAKTI_MSHIP_ERR_STATE   (-4)
#define SHAKTI_MSHIP_ERR_BUF     (-5)

struct shakti_mothership {
    struct shakti_heartbeat hb;
    struct shakti_mcp       mcp;
    struct shakti_matrix    mat;
    struct shakti_arena     arena;
    struct shakti_mini_ed   ed;
    uint32_t                resident_id;
    uint32_t                genesis_capsule_id;
    uint32_t                boot_shapes_placed;
    uint8_t                 booted;
};

int shakti_mothership_boot(struct shakti_mothership *ms, uint64_t owner_key);
int shakti_mothership_exec(struct shakti_mothership *ms,
                           uint64_t key,
                           const char *cmd_line,
                           struct shakti_diag_buf *out);

#endif /* SHAKTI_MOTHERSHIP_H */
