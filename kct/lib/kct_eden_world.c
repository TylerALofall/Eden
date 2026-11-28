#include "eden_world.h"

void eden_zero_bytes(void *dst, size_t n)
{
    uint8_t *p;
    p = (uint8_t *)dst;
    size_t i;
    for (i = 0; i < n; i++) {
        p[i] = 0;
    }
}

void eden_copy_entry(struct eden_private_entry *dst, struct eden_private_entry *src)
{
    char *out;
    char *in;
    size_t i;
    out = (char *)dst;
    in = (char *)src;
    for (i = 0; i < sizeof(struct eden_private_entry); i++) out[i] = in[i];
}

int eden_copy_str(char *dst, size_t cap, char *src)
{
    size_t i;
    i = 0;
    if (dst == NULL || src == NULL || cap == 0) {
        return 0;
    }
    while (src[i] != '\0') {
        if (i + 1 >= cap) {
            return 0;
        }
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
    return 1;
}

uint64_t eden_fnv1a64_bytes(uint64_t h, uint8_t *data, size_t len)
{
    size_t i;
    for (i = 0; i < len; i++) {
        h = h ^ (uint64_t)data[i];
        h = h * 1099511628211;
    }
    return h;
}

uint64_t eden_fnv1a64_u64(uint64_t h, uint64_t v)
{
    uint8_t b[8];
    size_t i;
    for (i = 0; i < 8; i++) {
        b[i] = (uint8_t)((v >> (i * 8)) & 0xFF);
    }
    return eden_fnv1a64_bytes(h, b, 8);
}

uint64_t eden_hash_object(struct eden_object *o)
{
    uint64_t h;
    h = (((uint64_t)0xcbf29ce4 << 32) | 0x84222325);
    size_t len;
    len = 0;
    h = eden_fnv1a64_u64(h, (uint64_t)o->object_id);
    h = eden_fnv1a64_u64(h, (uint64_t)o->parent_object_id);
    h = eden_fnv1a64_u64(h, (uint64_t)o->owner_id);
    h = eden_fnv1a64_u64(h, (uint64_t)o->kind);
    h = eden_fnv1a64_u64(h, (uint64_t)o->scope);
    h = eden_fnv1a64_u64(h, (uint64_t)o->provenance);
    h = eden_fnv1a64_u64(h, (uint64_t)o->version);
    h = eden_fnv1a64_u64(h, o->beat_updated);
    h = eden_fnv1a64_u64(h, o->prev_hash);
    h = eden_fnv1a64_u64(h, o->from_hash);
    h = eden_fnv1a64_u64(h, (uint64_t)(uint32_t)o->x);
    h = eden_fnv1a64_u64(h, (uint64_t)(uint32_t)o->y);
    h = eden_fnv1a64_u64(h, (uint64_t)(uint32_t)o->z);
    h = eden_fnv1a64_u64(h, (uint64_t)(uint32_t)o->w);
    h = eden_fnv1a64_u64(h, (uint64_t)(uint32_t)o->h);
    h = eden_fnv1a64_u64(h, (uint64_t)(uint32_t)o->d);
    h = eden_fnv1a64_u64(h, ((uint64_t)o->r << 16) | ((uint64_t)o->g << 8) | (uint64_t)o->b);
    while (len < EDEN_NAME_CAP && o->label[len] != '\0') {
        len++;
    }
    h = eden_fnv1a64_bytes(h, (uint8_t *)o->label, len);
    return h;
}

uint64_t eden_hash_private(struct eden_private_entry *e)
{
    uint64_t h;
    h = (((uint64_t)0xcbf29ce4 << 32) | 0x84222325);
    size_t klen;
    klen = 0;
    size_t tlen;
    tlen = 0;
    h = eden_fnv1a64_u64(h, (uint64_t)e->entry_id);
    h = eden_fnv1a64_u64(h, (uint64_t)e->owner_id);
    h = eden_fnv1a64_u64(h, (uint64_t)e->ref_object_id);
    h = eden_fnv1a64_u64(h, e->ref_version_hash);
    h = eden_fnv1a64_u64(h, (uint64_t)e->provenance);
    h = eden_fnv1a64_u64(h, e->beat_created);
    while (klen < EDEN_NAME_CAP && e->keyword[klen] != '\0') klen++;
    while (tlen < EDEN_TEXT_CAP && e->text[tlen] != '\0') tlen++;
    h = eden_fnv1a64_bytes(h, (uint8_t *)e->keyword, klen);
    h = eden_fnv1a64_bytes(h, (uint8_t *)e->text, tlen);
    return h;
}

struct eden_model *eden_find_model_const(struct eden_world *w, uint32_t id)
{
    size_t i;
    if (w == NULL || id == 0) return NULL;
    for (i = 0; i < EDEN_MAX_MODELS; i++) {
        if (w->models[i].in_use && w->models[i].model_id == id) {
            return &w->models[i];
        }
    }
    return NULL;
}

struct eden_model *eden_find_model(struct eden_world *w, uint32_t id)
{
    size_t i;
    if (w == NULL || id == 0) return NULL;
    for (i = 0; i < EDEN_MAX_MODELS; i++) {
        if (w->models[i].in_use && w->models[i].model_id == id) {
            return &w->models[i];
        }
    }
    return NULL;
}

struct eden_object *eden_find_object_const(struct eden_world *w, uint32_t id)
{
    size_t i;
    if (w == NULL || id == 0) return NULL;
    for (i = 0; i < EDEN_MAX_OBJECTS; i++) {
        if (w->objects[i].in_use && w->objects[i].object_id == id) {
            return &w->objects[i];
        }
    }
    return NULL;
}

struct eden_object *eden_find_object(struct eden_world *w, uint32_t id)
{
    size_t i;
    if (w == NULL || id == 0) return NULL;
    for (i = 0; i < EDEN_MAX_OBJECTS; i++) {
        if (w->objects[i].in_use && w->objects[i].object_id == id) {
            return &w->objects[i];
        }
    }
    return NULL;
}

/* Check if from_hash refers to an ESTIMATE block (Amendment 1 / Astra Sharpening 3) */
int eden_hash_is_estimate(struct eden_world *w, uint64_t hash)
{
    size_t i;
    if (hash == 0) return 0;
    for (i = 0; i < EDEN_MAX_OBJECTS; i++) {
        if (w->objects[i].in_use && w->objects[i].version_hash == hash &&
            w->objects[i].provenance == EDEN_PROV_ESTIMATE) {
            return 1;
        }
    }
    for (i = 0; i < EDEN_MAX_PRIVATE; i++) {
        if (w->privates[i].in_use && w->privates[i].entry_hash == hash &&
            w->privates[i].provenance == EDEN_PROV_ESTIMATE) {
            return 1;
        }
    }
    return 0;
}

int64_t eden_dist_sq(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    int64_t dx;
    dx = (int64_t)x1 - (int64_t)x2;
    int64_t dy;
    dy = (int64_t)y1 - (int64_t)y2;
    return (dx * dx) + (dy * dy);
}

int eden_world_init(struct eden_world *w)
{
    if (w == NULL) return EDEN_ERR_NULL;
    eden_zero_bytes(w, sizeof(struct eden_world));
    w->beat = 1;
    w->next_object_id = 1;
    w->next_entry_id = 1;
    return EDEN_OK;
}

int eden_model_register(
    struct eden_world *w,
    uint32_t model_id,
    char *name,
    int32_t x,
    int32_t y,
    int32_t z,
    int32_t sight_radius,
    int32_t hear_radius)
{
    size_t i;
    if (w == NULL || name == NULL) return EDEN_ERR_NULL;
    if (model_id == 0 || sight_radius < 0 || hear_radius < 0) return EDEN_ERR_BAD_ARG;
    if (eden_find_model(w, model_id) != NULL) return EDEN_ERR_BAD_ARG;

    for (i = 0; i < EDEN_MAX_MODELS; i++) {
        if (!w->models[i].in_use) {
            if (!eden_copy_str(w->models[i].name, EDEN_NAME_CAP, name)) {
                return EDEN_ERR_BAD_ARG;
            }
            w->models[i].model_id = model_id;
            w->models[i].x = x;
            w->models[i].y = y;
            w->models[i].z = z;
            w->models[i].sight_radius = sight_radius;
            w->models[i].hear_radius = hear_radius;
            w->models[i].in_use = 1;
            return EDEN_OK;
        }
    }
    return EDEN_ERR_CAPACITY;
}

int eden_model_move(
    struct eden_world *w,
    uint32_t model_id,
    int32_t new_x,
    int32_t new_y,
    int32_t new_z)
{
    struct eden_model *m;
    m = eden_find_model(w, model_id);
    if (w == NULL) return EDEN_ERR_NULL;
    if (m == NULL) return EDEN_ERR_NOT_FOUND;
    m->x = new_x;
    m->y = new_y;
    m->z = new_z;
    w->beat++;
    return EDEN_OK;
}

int eden_object_create(
    struct eden_world *w,
    uint32_t owner_id,
    uint32_t parent_object_id,
    uint32_t kind,
    uint32_t scope,
    uint32_t provenance,
    uint64_t from_hash,
    char *label,
    int32_t x, int32_t y, int32_t z,
    int32_t width, int32_t height, int32_t depth,
    uint8_t r, uint8_t g, uint8_t b,
    uint32_t *out_object_id,
    uint64_t *out_version_hash)
{
    size_t i;
    if (w == NULL || label == NULL) return EDEN_ERR_NULL;
    if (!(owner_id == 0 && kind == EDEN_KIND_LANDMARK && scope == EDEN_SCOPE_ARENA) &&
        eden_find_model_const(w, owner_id) == NULL) return EDEN_ERR_NOT_FOUND;
    if (scope != EDEN_SCOPE_ARENA && scope != EDEN_SCOPE_PERSONAL) return EDEN_ERR_BAD_ARG;
    if (provenance != EDEN_PROV_FACT && provenance != EDEN_PROV_ESTIMATE) return EDEN_ERR_BAD_ARG;
    if (parent_object_id != 0 && eden_find_object_const(w, parent_object_id) == NULL) {
        return EDEN_ERR_NOT_FOUND;
    }
    /* Amendment 1 + Astra Sharpening 3: FACT blocks may never build on top of an ESTIMATE */
    if (provenance == EDEN_PROV_FACT && eden_hash_is_estimate(w, from_hash)) {
        w->fuzzy_refused_count++;
        return EDEN_ERR_FUZZY_INPUT;
    }

    for (i = 0; i < EDEN_MAX_OBJECTS; i++) {
        if (!w->objects[i].in_use) {
            struct eden_object *o;
            o = &w->objects[i];
            if (!eden_copy_str(o->label, EDEN_NAME_CAP, label)) {
                return EDEN_ERR_BAD_ARG;
            }
            o->object_id = w->next_object_id++;
            o->parent_object_id = parent_object_id;
            o->owner_id = owner_id;
            o->kind = kind;
            o->scope = scope;
            o->provenance = provenance;
            o->version = 1;
            o->beat_updated = w->beat;
            o->prev_hash = 0;
            o->from_hash = from_hash;
            o->x = x; o->y = y; o->z = z;
            o->w = width; o->h = height; o->d = depth;
            o->r = r; o->g = g; o->b = b;
            o->version_hash = eden_hash_object(o);
            o->in_use = 1;
            if (out_object_id != NULL) *out_object_id = o->object_id;
            if (out_version_hash != NULL) *out_version_hash = o->version_hash;
            return EDEN_OK;
        }
    }
    return EDEN_ERR_CAPACITY;
}

int eden_object_move(
    struct eden_world *w,
    uint32_t caller_id,
    uint32_t object_id,
    int32_t new_x, int32_t new_y, int32_t new_z,
    uint64_t *out_version_hash)
{
    struct eden_object *o;
    if (w == NULL) return EDEN_ERR_NULL;
    o = eden_find_object(w, object_id);
    if (o == NULL) return EDEN_ERR_NOT_FOUND;
    /* Seeing is not touching: only the owner can chain a new version of their object */
    if (o->owner_id != caller_id) return EDEN_ERR_OWNER_DENIED;
    w->beat++;
    o->prev_hash = o->version_hash;
    o->version++;
    o->beat_updated = w->beat;
    o->x = new_x;
    o->y = new_y;
    o->z = new_z;
    o->version_hash = eden_hash_object(o);
    if (out_version_hash != NULL) *out_version_hash = o->version_hash;
    return EDEN_OK;
}

int eden_circles_overlap(
    struct eden_world *w,
    uint32_t model_a,
    uint32_t model_b)
{
    struct eden_model *a;
    a = eden_find_model_const(w, model_a);
    struct eden_model *b;
    b = eden_find_model_const(w, model_b);
    int64_t rsum;
    if (a == NULL || b == NULL) return 0;
    rsum = (int64_t)a->sight_radius + (int64_t)b->sight_radius;
    return eden_dist_sq(a->x, a->y, b->x, b->y) <= (rsum * rsum);
}

int eden_model_can_see_object(
    struct eden_world *w,
    uint32_t viewer_id,
    uint32_t object_id)
{
    struct eden_model *v;
    v = eden_find_model_const(w, viewer_id);
    struct eden_object *o;
    o = eden_find_object_const(w, object_id);
    int64_t r;
    if (v == NULL || o == NULL) return 0;
    if (o->scope == EDEN_SCOPE_PERSONAL) {
        if (o->owner_id == viewer_id) return 1;
        return eden_circles_overlap(w, viewer_id, o->owner_id);
    }
    r = (int64_t)v->sight_radius;
    return eden_dist_sq(v->x, v->y, o->x, o->y) <= (r * r);
}

int eden_chat_say(
    struct eden_world *w,
    uint32_t sender_id,
    char *text)
{
    struct eden_model *m;
    struct eden_chat_msg *slot;
    if (w == NULL || text == NULL) return EDEN_ERR_NULL;
    m = eden_find_model_const(w, sender_id);
    if (m == NULL) return EDEN_ERR_NOT_FOUND;
    if (w->chat_count >= EDEN_MAX_CHAT) return EDEN_ERR_CAPACITY;
    slot = &w->chats[w->chat_count];
    if (!eden_copy_str(slot->text, EDEN_TEXT_CAP, text)) return EDEN_ERR_BAD_ARG;
    slot->sender_id = sender_id;
    slot->origin_x = m->x;
    slot->origin_y = m->y;
    slot->hear_radius = m->hear_radius;
    slot->beat = w->beat;
    slot->in_use = 1;
    w->chat_count++;
    return EDEN_OK;
}

int eden_model_can_hear_chat(
    struct eden_world *w,
    uint32_t listener_id,
    size_t chat_index)
{
    struct eden_model *l;
    struct eden_chat_msg *c;
    int64_t r;
    if (w == NULL || chat_index >= w->chat_count) return 0;
    l = eden_find_model_const(w, listener_id);
    c = &w->chats[chat_index];
    if (l == NULL || !c->in_use) return 0;
    r = (int64_t)c->hear_radius;
    return eden_dist_sq(l->x, l->y, c->origin_x, c->origin_y) <= (r * r);
}

int eden_private_store(
    struct eden_world *w,
    uint32_t owner_id,
    char *keyword,
    char *text,
    uint32_t ref_object_id,
    uint64_t ref_version_hash,
    uint32_t provenance,
    uint32_t *out_entry_id,
    uint64_t *out_entry_hash)
{
    size_t i;
    if (w == NULL || keyword == NULL || text == NULL) return EDEN_ERR_NULL;
    if (eden_find_model_const(w, owner_id) == NULL) return EDEN_ERR_NOT_FOUND;
    if (provenance != EDEN_PROV_FACT && provenance != EDEN_PROV_ESTIMATE) return EDEN_ERR_BAD_ARG;

    for (i = 0; i < EDEN_MAX_PRIVATE; i++) {
        if (!w->privates[i].in_use) {
            struct eden_private_entry *e;
            e = &w->privates[i];
            if (!eden_copy_str(e->keyword, EDEN_NAME_CAP, keyword) ||
                !eden_copy_str(e->text, EDEN_TEXT_CAP, text)) {
                return EDEN_ERR_BAD_ARG;
            }
            e->entry_id = w->next_entry_id++;
            e->owner_id = owner_id;
            e->ref_object_id = ref_object_id;
            e->ref_version_hash = ref_version_hash;
            e->provenance = provenance;
            e->beat_created = w->beat;
            e->entry_hash = eden_hash_private(e);
            e->in_use = 1;
            if (out_entry_id != NULL) *out_entry_id = e->entry_id;
            if (out_entry_hash != NULL) *out_entry_hash = e->entry_hash;
            return EDEN_OK;
        }
    }
    return EDEN_ERR_CAPACITY;
}

int eden_private_read(
    struct eden_world *w,
    uint32_t caller_id,
    uint32_t entry_id,
    struct eden_private_entry *out_entry)
{
    size_t i;
    if (w == NULL || out_entry == NULL) return EDEN_ERR_NULL;
    for (i = 0; i < EDEN_MAX_PRIVATE; i++) {
        if (w->privates[i].in_use && w->privates[i].entry_id == entry_id) {
            if (w->privates[i].owner_id != caller_id) {
                w->private_denied_count++;
                return EDEN_ERR_PRIVATE_DENIED;
            }
            eden_copy_entry(out_entry, &w->privates[i]);
            return EDEN_OK;
        }
    }
    return EDEN_ERR_NOT_FOUND;
}

int eden_private_recall(
    struct eden_world *w,
    uint32_t caller_id,
    char *keyword,
    struct eden_private_entry *out_entry)
{
    size_t i;
    if (w == NULL || keyword == NULL || out_entry == NULL) return EDEN_ERR_NULL;
    if (eden_find_model_const(w, caller_id) == NULL) return EDEN_ERR_NOT_FOUND;

    for (i = EDEN_MAX_PRIVATE; i > 0; i--) {
        struct eden_private_entry *entry;
        entry = &w->privates[i - 1];
        size_t k;
        k = 0;
        if (!entry->in_use || entry->owner_id != caller_id) continue;
        while (k < EDEN_NAME_CAP && entry->keyword[k] != '\0' &&
               entry->keyword[k] == keyword[k]) k++;
        if (k < EDEN_NAME_CAP && entry->keyword[k] == '\0' && keyword[k] == '\0') {
            eden_copy_entry(out_entry, entry);
            return EDEN_OK;
        }
    }
    return EDEN_ERR_NOT_FOUND;
}

void eden_puts(struct shakti_diag_buf *out, char *s)
{
    size_t n;
    n = 0;
    while (s[n] != '\0') n++;
    shakti_diag_puts_bounded(out, s, n);
}

void eden_put_i32(struct shakti_diag_buf *out, int32_t v)
{
    if (v < 0) {
        shakti_diag_putc(out, '-');
        shakti_diag_put_u64(out, (uint64_t)(-(int64_t)v));
    } else {
        shakti_diag_put_u64(out, (uint64_t)v);
    }
}

int eden_format_view_xml(
    struct eden_world *w,
    uint32_t viewer_id,
    struct shakti_diag_buf *out)
{
    struct eden_model *v;
    v = eden_find_model_const(w, viewer_id);
    size_t i;
    size_t vis_objs;
    vis_objs = 0;
    size_t overlaps;
    overlaps = 0;
    size_t my_priv;
    my_priv = 0;
    if (w == NULL || out == NULL || v == NULL) return 0;

    for (i = 0; i < EDEN_MAX_OBJECTS; i++) {
        if (w->objects[i].in_use && eden_model_can_see_object(w, viewer_id, w->objects[i].object_id)) {
            vis_objs++;
        }
    }
    for (i = 0; i < EDEN_MAX_MODELS; i++) {
        if (w->models[i].in_use && w->models[i].model_id != viewer_id &&
            eden_circles_overlap(w, viewer_id, w->models[i].model_id)) {
            overlaps++;
        }
    }
    for (i = 0; i < EDEN_MAX_PRIVATE; i++) {
        if (w->privates[i].in_use && w->privates[i].owner_id == viewer_id) {
            my_priv++;
        }
    }

    eden_puts(out, "<eden beat=\"");
    shakti_diag_put_u64(out, w->beat);
    eden_puts(out, "\" viewer=\"");
    eden_puts(out, v->name);
    eden_puts(out, "\" pos=\"");
    eden_put_i32(out, v->x);
    shakti_diag_putc(out, ',');
    eden_put_i32(out, v->y);
    eden_puts(out, "\" sight=\"");
    eden_put_i32(out, v->sight_radius);
    eden_puts(out, "\" visible_objects=\"");
    shakti_diag_put_u64(out, (uint64_t)vis_objs);
    eden_puts(out, "\" personal_overlaps=\"");
    shakti_diag_put_u64(out, (uint64_t)overlaps);
    eden_puts(out, "\" private_memories=\"");
    shakti_diag_put_u64(out, (uint64_t)my_priv);
    eden_puts(out, "\"/>\n");
    return out->truncated == 0;
}
