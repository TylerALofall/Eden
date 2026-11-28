/*
 * kernel/shakti_arena.c
 *
 * Shakti 3D Spatial Arena: build-once object classes, integer (x,y,z) world
 * instances, capability-keyed private rooms/gardens, and COM1 spatial compass.
 *
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 */

#include "shakti_arena.h"

static void ar_copy_str(char *dst, size_t cap, const char *src)
{
    size_t i = 0U;
    if (dst == NULL || cap == 0U) {
        return;
    }
    if (src != NULL) {
        while (i + 1U < cap && src[i] != '\0') {
            dst[i] = src[i];
            i++;
        }
    }
    while (i < cap) {
        dst[i] = '\0';
        i++;
    }
}

static size_t ar_str_len(const char *s)
{
    size_t n = 0U;
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

static const char *ar_cls_name(uint8_t cls)
{
    if (cls == SHAKTI_CLS_WORKBENCH)      return "WORKBENCH";
    if (cls == SHAKTI_CLS_GARDEN_PLOT)    return "GARDEN_PLOT";
    if (cls == SHAKTI_CLS_EXCHANGE_TABLE) return "EXCHANGE_TABLE";
    if (cls == SHAKTI_CLS_MAILBOX)        return "MAILBOX";
    if (cls == SHAKTI_CLS_WRESTLING_MAT)  return "WRESTLING_MAT";
    if (cls == SHAKTI_CLS_LEDGER_STONE)   return "LEDGER_STONE";
    return "NONE";
}

static const struct shakti_resident *ar_find_res_const(const struct shakti_arena *ar, uint32_t res_id)
{
    uint32_t i;
    for (i = 0U; i < SHAKTI_ARENA_MAX_RESIDENTS; i++) {
        if (ar->residents[i].in_use != 0U && ar->residents[i].id == res_id) {
            return &ar->residents[i];
        }
    }
    return NULL;
}

static struct shakti_resident *ar_find_res(struct shakti_arena *ar, uint32_t res_id)
{
    uint32_t i;
    for (i = 0U; i < SHAKTI_ARENA_MAX_RESIDENTS; i++) {
        if (ar->residents[i].in_use != 0U && ar->residents[i].id == res_id) {
            return &ar->residents[i];
        }
    }
    return NULL;
}

static int ar_put_i32(struct shakti_diag_buf *out, int32_t v)
{
    if (v < 0) {
        if (!shakti_diag_puts_bounded(out, "-", 1U)) {
            return 0;
        }
        return shakti_diag_put_u64(out, (uint64_t)(0 - v));
    }
    return shakti_diag_put_u64(out, (uint64_t)v);
}

void shakti_arena_init(struct shakti_arena *ar)
{
    uint32_t i;
    if (ar == NULL) {
        return;
    }
    for (i = 0U; i < SHAKTI_ARENA_MAX_RESIDENTS; i++) {
        ar->residents[i].id = 0U;
        ar->residents[i].owner_key = 0ULL;
        ar->residents[i].x = 0;
        ar->residents[i].y = 0;
        ar->residents[i].z = 0;
        ar->residents[i].growth_level = 0U;
        ar->residents[i].in_use = 0U;
        ar_copy_str(ar->residents[i].name, SHAKTI_ARENA_NAME_CAP, "");
    }
    for (i = 0U; i < SHAKTI_ARENA_MAX_ENTITIES; i++) {
        ar->entities[i].id = 0U;
        ar->entities[i].owner_resident_id = 0U;
        ar->entities[i].cls = SHAKTI_CLS_NONE;
        ar->entities[i].zone = SHAKTI_ZONE_PLAZA;
        ar->entities[i].in_use = 0U;
        ar->entities[i].x = 0;
        ar->entities[i].y = 0;
        ar->entities[i].z = 0;
        ar->entities[i].state_val = 0U;
        ar_copy_str(ar->entities[i].label, SHAKTI_ARENA_NAME_CAP, "");
    }
}

int shakti_arena_register_resident(struct shakti_arena *ar,
                                   const char *name,
                                   uint64_t owner_key,
                                   int32_t start_x,
                                   int32_t start_y,
                                   int32_t start_z,
                                   uint32_t *out_res_id)
{
    uint32_t i;
    if (ar == NULL || name == NULL || out_res_id == NULL) {
        return SHAKTI_ARENA_ERR_NULL;
    }
    for (i = 0U; i < SHAKTI_ARENA_MAX_RESIDENTS; i++) {
        if (ar->residents[i].in_use == 0U) {
            uint32_t rid = i + 1U;
            ar->residents[i].id = rid;
            ar->residents[i].owner_key = owner_key;
            ar->residents[i].x = start_x;
            ar->residents[i].y = start_y;
            ar->residents[i].z = start_z;
            ar->residents[i].growth_level = 1U; /* Starts small, grows as builds stack */
            ar->residents[i].in_use = 1U;
            ar_copy_str(ar->residents[i].name, SHAKTI_ARENA_NAME_CAP, name);
            *out_res_id = rid;
            return SHAKTI_ARENA_OK;
        }
    }
    return SHAKTI_ARENA_ERR_FULL;
}

int shakti_arena_move(struct shakti_arena *ar,
                      uint32_t res_id,
                      uint64_t key,
                      int32_t dx,
                      int32_t dy,
                      int32_t dz)
{
    struct shakti_resident *r;
    if (ar == NULL) {
        return SHAKTI_ARENA_ERR_NULL;
    }
    r = ar_find_res(ar, res_id);
    if (r == NULL) {
        return SHAKTI_ARENA_ERR_NOTFOUND;
    }
    if (r->owner_key != key) {
        return SHAKTI_ARENA_ERR_KEY;
    }
    r->x += dx;
    r->y += dy;
    r->z += dz;
    return SHAKTI_ARENA_OK;
}

int shakti_arena_spawn(struct shakti_arena *ar,
                       uint32_t res_id,
                       uint64_t key,
                       uint8_t cls,
                       uint8_t zone,
                       int32_t x,
                       int32_t y,
                       int32_t z,
                       uint32_t state_val,
                       const char *label,
                       uint32_t *out_ent_id)
{
    struct shakti_resident *r;
    uint32_t i;
    if (ar == NULL || label == NULL || out_ent_id == NULL) {
        return SHAKTI_ARENA_ERR_NULL;
    }
    if (cls < SHAKTI_CLS_WORKBENCH || cls > SHAKTI_CLS_LEDGER_STONE) {
        return SHAKTI_ARENA_ERR_CLASS;
    }
    r = ar_find_res(ar, res_id);
    if (r == NULL) {
        return SHAKTI_ARENA_ERR_NOTFOUND;
    }
    if (r->owner_key != key) {
        return SHAKTI_ARENA_ERR_KEY;
    }
    for (i = 0U; i < SHAKTI_ARENA_MAX_ENTITIES; i++) {
        if (ar->entities[i].in_use == 0U) {
            uint32_t eid = i + 1U;
            ar->entities[i].id = eid;
            ar->entities[i].owner_resident_id = res_id;
            ar->entities[i].cls = cls;
            ar->entities[i].zone = (zone == SHAKTI_ZONE_PRIVATE) ? SHAKTI_ZONE_PRIVATE : SHAKTI_ZONE_PLAZA;
            ar->entities[i].in_use = 1U;
            ar->entities[i].x = x;
            ar->entities[i].y = y;
            ar->entities[i].z = z;
            ar->entities[i].state_val = state_val;
            ar_copy_str(ar->entities[i].label, SHAKTI_ARENA_NAME_CAP, label);
            r->growth_level++;
            *out_ent_id = eid;
            return SHAKTI_ARENA_OK;
        }
    }
    return SHAKTI_ARENA_ERR_FULL;
}

int shakti_arena_can_access(const struct shakti_arena *ar,
                            uint32_t caller_res_id,
                            uint64_t caller_key,
                            uint32_t ent_id)
{
    uint32_t i;
    const struct shakti_resident *r;
    if (ar == NULL) {
        return SHAKTI_ARENA_ERR_NULL;
    }
    for (i = 0U; i < SHAKTI_ARENA_MAX_ENTITIES; i++) {
        if (ar->entities[i].in_use != 0U && ar->entities[i].id == ent_id) {
            if (ar->entities[i].zone == SHAKTI_ZONE_PLAZA) {
                return SHAKTI_ARENA_OK;
            }
            /* Private zone: strictly owner resident with matching capability key */
            if (ar->entities[i].owner_resident_id != caller_res_id) {
                return SHAKTI_ARENA_ERR_KEY;
            }
            r = ar_find_res_const(ar, caller_res_id);
            if (r == NULL || r->owner_key != caller_key) {
                return SHAKTI_ARENA_ERR_KEY;
            }
            return SHAKTI_ARENA_OK;
        }
    }
    return SHAKTI_ARENA_ERR_NOTFOUND;
}

int shakti_arena_format_compass(const struct shakti_arena *ar,
                                uint32_t res_id,
                                uint64_t key,
                                struct shakti_diag_buf *out)
{
    const struct shakti_resident *r;
    uint32_t i;
    if (ar == NULL || out == NULL) {
        return SHAKTI_ARENA_ERR_NULL;
    }
    r = ar_find_res_const(ar, res_id);
    if (r == NULL) {
        return SHAKTI_ARENA_ERR_NOTFOUND;
    }
    if (r->owner_key != key) {
        return SHAKTI_ARENA_ERR_KEY;
    }

    if (!shakti_diag_puts_bounded(out, "ARENA: ", 7U) ||
        !shakti_diag_puts_bounded(out, r->name, ar_str_len(r->name)) ||
        !shakti_diag_puts_bounded(out, " AT (", 5U) ||
        !ar_put_i32(out, r->x) || !shakti_diag_puts_bounded(out, ",", 1U) ||
        !ar_put_i32(out, r->y) || !shakti_diag_puts_bounded(out, ",", 1U) ||
        !ar_put_i32(out, r->z) || !shakti_diag_puts_bounded(out, ") LVL=", 6U) ||
        !shakti_diag_put_u64(out, (uint64_t)r->growth_level) ||
        !shakti_diag_puts_bounded(out, "\r\n", 2U)) {
        return SHAKTI_ARENA_ERR_BUF;
    }

    for (i = 0U; i < SHAKTI_ARENA_MAX_ENTITIES; i++) {
        const struct shakti_entity *e = &ar->entities[i];
        const char *cname;
        if (e->in_use == 0U) {
            continue;
        }
        /* Never leak private entities owned by other residents */
        if (e->zone == SHAKTI_ZONE_PRIVATE && e->owner_resident_id != res_id) {
            continue;
        }
        cname = ar_cls_name(e->cls);
        if (!shakti_diag_puts_bounded(out, "  ", 2U) ||
            !shakti_diag_puts_bounded(out, cname, ar_str_len(cname)) ||
            !shakti_diag_puts_bounded(out, " [", 2U) ||
            !shakti_diag_puts_bounded(out, e->label, ar_str_len(e->label)) ||
            !shakti_diag_puts_bounded(out, "] (", 3U) ||
            !ar_put_i32(out, e->x) || !shakti_diag_puts_bounded(out, ",", 1U) ||
            !ar_put_i32(out, e->y) || !shakti_diag_puts_bounded(out, ",", 1U) ||
            !ar_put_i32(out, e->z) || !shakti_diag_puts_bounded(out, ") ", 2U) ||
            !shakti_diag_puts_bounded(out, (e->zone == SHAKTI_ZONE_PRIVATE) ? "PRIVATE\r\n" : "PLAZA\r\n",
                                      (e->zone == SHAKTI_ZONE_PRIVATE) ? 9U : 7U)) {
            return SHAKTI_ARENA_ERR_BUF;
        }
    }
    return SHAKTI_ARENA_OK;
}
