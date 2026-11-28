#ifndef EDEN_GARDEN_H
#define EDEN_GARDEN_H

#include <stddef.h>
#include <stdint.h>
#include "eden_zone.h"

/*
 * Eden Garden - Open, Unbuilt Natural Land for Model Construction
 * (Freestanding ISO C99, Zero-Heap, Zero-Float).
 *
 * Map bounds: X in [-20000, 20000], Y in [-20000, 20000], Z in [-50, 500].
 * Empty land costs zero bytes; only objects occupy slots.
 * Starts with zero pre-built houses so models claim open ground and build
 * their own homes, workshops, and lore structures.
 */

#define EDEN_GARDEN_MIN_XY  (-20000)
#define EDEN_GARDEN_MAX_XY  (20000)
#define EDEN_GARDEN_MIN_Z   (-50)
#define EDEN_GARDEN_MAX_Z   (500)

#define EDEN_GARDEN_EAST_GATE_X  19900
#define EDEN_GARDEN_EAST_GATE_Y  0
#define EDEN_GARDEN_EAST_GATE_Z  0
#define EDEN_GARDEN_EAST_GATE_R  25

int eden_garden_init(struct eden_zone *z);

size_t eden_garden_count_kind(struct eden_zone *z, uint32_t kind);

int eden_garden_is_open_ground(
    struct eden_zone *z,
    int32_t x, int32_t y,
    int32_t w, int32_t h
);

#endif /* EDEN_GARDEN_H */
