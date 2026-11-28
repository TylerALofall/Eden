#include "eden_garden.h"

int eg_add_landmark(
    struct eden_zone *z,
    char *label,
    int32_t x, int32_t y, int32_t zpos,
    int32_t w, int32_t h, int32_t d,
    uint8_t r, uint8_t g, uint8_t b)
{
    return eden_object_create(
        &z->world,
        0,
        0,
        EDEN_KIND_LANDMARK,
        EDEN_SCOPE_ARENA,
        EDEN_PROV_FACT,
        0,
        label,
        x, y, zpos,
        w, h, d,
        r, g, b,
        NULL,
        NULL
    );
}

int eden_garden_init(struct eden_zone *z)
{
    int rc;
    if (z == NULL) return EDEN_ERR_NULL;

    rc = eden_zone_init(
        z,
        "eden_garden",
        EDEN_GARDEN_MIN_XY, EDEN_GARDEN_MAX_XY,
        EDEN_GARDEN_MIN_XY, EDEN_GARDEN_MAX_XY,
        EDEN_GARDEN_MIN_Z,  EDEN_GARDEN_MAX_Z
    );
    if (rc != EDEN_OK) return rc;

    /* Natural landmarks only - zero pre-built houses */
    rc = eg_add_landmark(z, "central_clearing",    0,     0, 0,  40,  40,  1,  76, 153,  64);
    if (rc != EDEN_OK) return rc;
    rc = eg_add_landmark(z, "east_spring",       -25,    18, 0,  12,  12,  2,  48, 148, 224);
    if (rc != EDEN_OK) return rc;
    rc = eg_add_landmark(z, "garden_creek",      -10,    14, 0,  30,   4,  1,  56, 160, 232);
    if (rc != EDEN_OK) return rc;
    rc = eg_add_landmark(z, "ancient_oak",        12,   -16, 0,   8,   8, 22,  42, 110,  48);
    if (rc != EDEN_OK) return rc;
    rc = eg_add_landmark(z, "flower_meadow",     -40,   -30, 0,  60,  60,  1, 120, 185,  82);
    if (rc != EDEN_OK) return rc;
    rc = eg_add_landmark(z, "stone_path",        100,     0, 0, 200,   6,  1, 168, 162, 148);
    if (rc != EDEN_OK) return rc;
    rc = eg_add_landmark(z, "east_wall_north", 19900,   250, 0,  10, 480, 40, 140, 134, 126);
    if (rc != EDEN_OK) return rc;
    rc = eg_add_landmark(z, "east_wall_south", 19900,  -250, 0,  10, 480, 40, 140, 134, 126);
    if (rc != EDEN_OK) return rc;
    rc = eg_add_landmark(z, "east_gate_marker", 19900,    0, 0,  10,  20, 20, 235, 140,  40);
    if (rc != EDEN_OK) return rc;

    /* East opening portal out of the garden */
    rc = eden_zone_add_portal(
        z,
        "command_tower",
        EDEN_GARDEN_EAST_GATE_X,
        EDEN_GARDEN_EAST_GATE_Y,
        EDEN_GARDEN_EAST_GATE_Z,
        EDEN_GARDEN_EAST_GATE_R
    );
    return rc;
}

size_t eden_garden_count_kind(struct eden_zone *z, uint32_t kind)
{
    size_t i;
    size_t cnt;
    cnt = 0;
    if (z == NULL) return 0;
    for (i = 0; i < EDEN_MAX_OBJECTS; i++) {
        if (z->world.objects[i].in_use && z->world.objects[i].kind == kind) {
            cnt++;
        }
    }
    return cnt;
}

int eden_garden_is_open_ground(
    struct eden_zone *z,
    int32_t x, int32_t y,
    int32_t w, int32_t h)
{
    size_t i;
    int64_t ax1;
    int64_t ax2;
    int64_t ay1;
    int64_t ay2;
    if (z == NULL || w <= 0 || h <= 0) return 0;
    ax1 = (int64_t)x;
    ax2 = (int64_t)x + (int64_t)w;
    ay1 = (int64_t)y;
    ay2 = (int64_t)y + (int64_t)h;
    if (ax1 < (int64_t)z->min_x || ax2 > (int64_t)z->max_x ||
        ay1 < (int64_t)z->min_y || ay2 > (int64_t)z->max_y) {
        return 0;
    }
    for (i = 0; i < EDEN_MAX_OBJECTS; i++) {
        struct eden_object *o;
        o = &z->world.objects[i];
        int64_t bx1;
        int64_t bx2;
        int64_t by1;
        int64_t by2;
        if (!o->in_use) continue;
        if (o->scope != EDEN_SCOPE_ARENA) continue;
        /* Ground/clearing/meadow/path are walkable open land; solid landmarks & houses block */
        if (o->kind == EDEN_KIND_LANDMARK && o->d <= 1) continue;
        bx1 = (int64_t)o->x;
        bx2 = (int64_t)o->x + (int64_t)o->w;
        by1 = (int64_t)o->y;
        by2 = (int64_t)o->y + (int64_t)o->h;
        if (ax1 < bx2 && ax2 > bx1 && ay1 < by2 && ay2 > by1) {
            return 0;
        }
    }
    return 1;
}
