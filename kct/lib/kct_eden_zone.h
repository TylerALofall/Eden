#ifndef EDEN_ZONE_H
#define EDEN_ZONE_H

#include <stddef.h>
#include <stdint.h>
#include "eden_world.h"
#include "diag_fmt.h"

/*
 * Eden Zone 1 - Classic EverQuest-Inspired Deterministic Zone Layer
 * (Freestanding ISO C99, Zero-Heap, Zero-Float).
 *
 * Wraps struct eden_world with named zone bounds, zone-line portals,
 * private 1-to-1 /tell whispers, zone-wide /shout, proximity /say & /em,
 * /loc, /who, /look, /move, and /inspect - all plain-text screen-reader
 * friendly and strictly enforcing Personal Space overlap + Private Space isolation.
 */

#define EDEN_ZONE_MAX_EVENTS   48
#define EDEN_ZONE_MAX_PORTALS   4
#define EDEN_ZONE_LINE_CAP    128

#define EDEN_EVT_SAY    1
#define EDEN_EVT_SHOUT  2
#define EDEN_EVT_EMOTE  3
#define EDEN_EVT_TELL   4
#define EDEN_EVT_OOC    5

#define EDEN_ZONE_ERR_BOUNDS    10
#define EDEN_ZONE_ERR_SYNTAX    11
#define EDEN_ZONE_ERR_RANGE     12
#define EDEN_ZONE_ERR_OCCUPIED  13

struct eden_portal {
    char    target_zone[EDEN_NAME_CAP];
    int32_t x;
    int32_t y;
    int32_t z;
    int32_t trigger_radius;
    uint8_t in_use;
};

struct eden_zone_event {
    uint32_t event_id;
    uint32_t kind;
    uint32_t sender_id;
    uint32_t target_id; /* non-zero only for EDEN_EVT_TELL */
    int32_t  origin_x;
    int32_t  origin_y;
    int32_t  radius;    /* hear_radius for SAY, sight_radius for EMOTE, 0 for SHOUT/OOC/TELL */
    uint64_t beat;
    char     rendered[EDEN_ZONE_LINE_CAP];
    uint8_t  in_use;
};

struct eden_zone {
    char              zone_name[EDEN_NAME_CAP];
    int32_t min_x;
    int32_t max_x;
    int32_t min_y;
    int32_t max_y;
    int32_t min_z;
    int32_t max_z;
    struct eden_world world;
    struct eden_portal portals[EDEN_ZONE_MAX_PORTALS];
    size_t            portal_count;
    struct eden_zone_event events[EDEN_ZONE_MAX_EVENTS];
    size_t            event_count;
    uint32_t          next_event_id;
    uint64_t          tell_denied_count;
};

int eden_zone_init(
    struct eden_zone *z,
    char *zone_name,
    int32_t min_x, int32_t max_x,
    int32_t min_y, int32_t max_y,
    int32_t min_z, int32_t max_z
);

int eden_zone_add_portal(
    struct eden_zone *z,
    char *target_zone,
    int32_t x, int32_t y, int32_t zpos,
    int32_t trigger_radius
);

/* Execute a classic slash command (/loc, /who, /look, /move, /say, /shout, /em, /tell, /inspect, /ooc) */
int eden_zone_exec_cmd(
    struct eden_zone *z,
    uint32_t caller_id,
    char *cmd,
    struct shakti_diag_buf *out
);

/* Check whether listener_id is allowed to witness/receive event_index (returns EDEN_OK, EDEN_ERR_PRIVATE_DENIED, or EDEN_ZONE_ERR_RANGE) */
int eden_zone_read_event(
    struct eden_zone *z,
    uint32_t listener_id,
    size_t event_index,
    struct shakti_diag_buf *out
);

#endif /* EDEN_ZONE_H */
