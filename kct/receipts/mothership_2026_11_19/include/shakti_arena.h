/*
 * include/shakti_arena.h
 *
 * Shakti 3D Spatial Arena: build-once object classes, integer (x,y,z) world
 * instances, capability-keyed private rooms/gardens, shared plaza exchange,
 * and plain-text spatial compass for screen-reader / COM1 accessibility.
 *
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 */

#ifndef SHAKTI_ARENA_H
#define SHAKTI_ARENA_H

#include <stdint.h>
#include <stddef.h>
#include "diag_fmt.h"

#define SHAKTI_ARENA_MAX_ENTITIES   32U
#define SHAKTI_ARENA_MAX_RESIDENTS  8U
#define SHAKTI_ARENA_NAME_CAP       24U

/* Build-once object classes */
#define SHAKTI_CLS_NONE             0U
#define SHAKTI_CLS_WORKBENCH        1U
#define SHAKTI_CLS_GARDEN_PLOT      2U
#define SHAKTI_CLS_EXCHANGE_TABLE   3U
#define SHAKTI_CLS_MAILBOX          4U
#define SHAKTI_CLS_WRESTLING_MAT    5U
#define SHAKTI_CLS_LEDGER_STONE     6U

/* Zone visibility */
#define SHAKTI_ZONE_PLAZA           0U /* Shared Arena Plaza */
#define SHAKTI_ZONE_PRIVATE         1U /* Keyed personal room/garden */

#define SHAKTI_ARENA_OK             0
#define SHAKTI_ARENA_ERR_NULL       (-1)
#define SHAKTI_ARENA_ERR_KEY        (-2)
#define SHAKTI_ARENA_ERR_FULL       (-3)
#define SHAKTI_ARENA_ERR_NOTFOUND   (-4)
#define SHAKTI_ARENA_ERR_CLASS      (-5)
#define SHAKTI_ARENA_ERR_BUF        (-6)

struct shakti_resident {
    uint32_t id;
    uint64_t owner_key; /* Held solely by resident; kernel never exposes */
    int32_t  x;
    int32_t  y;
    int32_t  z;
    uint32_t growth_level; /* Starts small (1), grows as verified artifacts stack */
    uint8_t  in_use;
    char     name[SHAKTI_ARENA_NAME_CAP];
};

struct shakti_entity {
    uint32_t id;
    uint32_t owner_resident_id;
    uint8_t  cls;
    uint8_t  zone;
    uint8_t  in_use;
    int32_t  x;
    int32_t  y;
    int32_t  z;
    uint32_t state_val; /* e.g., seed/sprout/tree or tick-handicap on mat */
    char     label[SHAKTI_ARENA_NAME_CAP];
};

struct shakti_arena {
    struct shakti_resident residents[SHAKTI_ARENA_MAX_RESIDENTS];
    struct shakti_entity   entities[SHAKTI_ARENA_MAX_ENTITIES];
};

void shakti_arena_init(struct shakti_arena *ar);
int  shakti_arena_register_resident(struct shakti_arena *ar,
                                    const char *name,
                                    uint64_t owner_key,
                                    int32_t start_x,
                                    int32_t start_y,
                                    int32_t start_z,
                                    uint32_t *out_res_id);
int  shakti_arena_move(struct shakti_arena *ar,
                       uint32_t res_id,
                       uint64_t key,
                       int32_t dx,
                       int32_t dy,
                       int32_t dz);
int  shakti_arena_spawn(struct shakti_arena *ar,
                        uint32_t res_id,
                        uint64_t key,
                        uint8_t cls,
                        uint8_t zone,
                        int32_t x,
                        int32_t y,
                        int32_t z,
                        uint32_t state_val,
                        const char *label,
                        uint32_t *out_ent_id);
int  shakti_arena_can_access(const struct shakti_arena *ar,
                             uint32_t caller_res_id,
                             uint64_t caller_key,
                             uint32_t ent_id);
int  shakti_arena_format_compass(const struct shakti_arena *ar,
                                 uint32_t res_id,
                                 uint64_t key,
                                 struct shakti_diag_buf *out);

#endif /* SHAKTI_ARENA_H */
