#include "eden_zone.h"

void ez_zero(void *dst, size_t n)
{
    uint8_t *p;
    p = (uint8_t *)dst;
    size_t i;
    for (i = 0; i < n; i++) p[i] = 0;
}

size_t ez_strlen(char *s)
{
    size_t n;
    n = 0;
    if (s == NULL) return 0;
    while (s[n] != '\0') n++;
    return n;
}

int ez_streq(char *a, char *b)
{
    size_t i;
    i = 0;
    if (a == NULL || b == NULL) return 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) return 0;
        i++;
    }
    return a[i] == b[i];
}

int ez_copy(char *dst, size_t cap, char *src)
{
    size_t i;
    i = 0;
    if (dst == NULL || src == NULL || cap == 0) return 0;
    while (src[i] != '\0') {
        if (i + 1 >= cap) return 0;
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
    return 1;
}

int ez_starts_with(char *s, char *prefix)
{
    size_t i;
    i = 0;
    if (s == NULL || prefix == NULL) return 0;
    while (prefix[i] != '\0') {
        if (s[i] != prefix[i]) return 0;
        i++;
    }
    return 1;
}

void ez_puts(struct shakti_diag_buf *out, char *s)
{
    shakti_diag_puts_bounded(out, s, ez_strlen(s));
}

void ez_put_i32(struct shakti_diag_buf *out, int32_t v)
{
    if (v < 0) {
        shakti_diag_putc(out, '-');
        shakti_diag_put_u64(out, (uint64_t)(-(int64_t)v));
    } else {
        shakti_diag_put_u64(out, (uint64_t)v);
    }
}

int ez_parse_i32(char **p, int32_t *out_v)
{
    char *s;
    s = *p;
    int neg;
    neg = 0;
    int64_t val;
    val = 0;
    int digits;
    digits = 0;
    while (*s == ' ') s++;
    if (*s == '-') { neg = 1; s++; }
    else if (*s == '+') { s++; }
    while (*s >= '0' && *s <= '9') {
        val = val * 10 + (int64_t)(*s - '0');
        if (val > 1000000) return 0;
        digits = 1;
        s++;
    }
    if (!digits) return 0;
    if (neg) val = -val;
    *out_v = (int32_t)val;
    *p = s;
    return 1;
}

struct eden_model *ez_find_model_id(struct eden_zone *z, uint32_t id)
{
    size_t i;
    for (i = 0; i < EDEN_MAX_MODELS; i++) {
        if (z->world.models[i].in_use && z->world.models[i].model_id == id) {
            return &z->world.models[i];
        }
    }
    return NULL;
}

struct eden_model *ez_find_model_name(struct eden_zone *z, char *name)
{
    size_t i;
    for (i = 0; i < EDEN_MAX_MODELS; i++) {
        if (z->world.models[i].in_use && ez_streq(z->world.models[i].name, name)) {
            return &z->world.models[i];
        }
    }
    return NULL;
}

int64_t ez_dist_sq(int32_t x1, int32_t y1, int32_t x2, int32_t y2)
{
    int64_t dx;
    dx = (int64_t)x1 - (int64_t)x2;
    int64_t dy;
    dy = (int64_t)y1 - (int64_t)y2;
    return (dx * dx) + (dy * dy);
}

int ez_record_event(
    struct eden_zone *z,
    uint32_t kind,
    uint32_t sender_id,
    uint32_t target_id,
    int32_t ox, int32_t oy,
    int32_t radius,
    char *rendered)
{
    struct eden_zone_event *ev;
    if (z->event_count >= EDEN_ZONE_MAX_EVENTS) return EDEN_ERR_CAPACITY;
    ev = &z->events[z->event_count];
    if (!ez_copy(ev->rendered, EDEN_ZONE_LINE_CAP, rendered)) return EDEN_ERR_BAD_ARG;
    ev->event_id = z->next_event_id++;
    ev->kind = kind;
    ev->sender_id = sender_id;
    ev->target_id = target_id;
    ev->origin_x = ox;
    ev->origin_y = oy;
    ev->radius = radius;
    ev->beat = z->world.beat;
    ev->in_use = 1;
    z->event_count++;
    return EDEN_OK;
}

int eden_zone_init(
    struct eden_zone *z,
    char *zone_name,
    int32_t min_x, int32_t max_x,
    int32_t min_y, int32_t max_y,
    int32_t min_z, int32_t max_z)
{
    if (z == NULL || zone_name == NULL) return EDEN_ERR_NULL;
    if (min_x > max_x || min_y > max_y || min_z > max_z) return EDEN_ERR_BAD_ARG;
    ez_zero(z, sizeof(struct eden_zone));
    if (!ez_copy(z->zone_name, EDEN_NAME_CAP, zone_name)) return EDEN_ERR_BAD_ARG;
    z->min_x = min_x; z->max_x = max_x;
    z->min_y = min_y; z->max_y = max_y;
    z->min_z = min_z; z->max_z = max_z;
    z->next_event_id = 1;
    return eden_world_init(&z->world);
}

int eden_zone_add_portal(
    struct eden_zone *z,
    char *target_zone,
    int32_t x, int32_t y, int32_t zpos,
    int32_t trigger_radius)
{
    struct eden_portal *p;
    if (z == NULL || target_zone == NULL) return EDEN_ERR_NULL;
    if (trigger_radius < 0) return EDEN_ERR_BAD_ARG;
    if (z->portal_count >= EDEN_ZONE_MAX_PORTALS) return EDEN_ERR_CAPACITY;
    p = &z->portals[z->portal_count];
    if (!ez_copy(p->target_zone, EDEN_NAME_CAP, target_zone)) return EDEN_ERR_BAD_ARG;
    p->x = x; p->y = y; p->z = zpos;
    p->trigger_radius = trigger_radius;
    p->in_use = 1;
    z->portal_count++;
    return EDEN_OK;
}

int eden_zone_exec_cmd(
    struct eden_zone *z,
    uint32_t caller_id,
    char *cmd,
    struct shakti_diag_buf *out)
{
    struct eden_model *m;
    if (z == NULL || cmd == NULL || out == NULL) return EDEN_ERR_NULL;
    m = ez_find_model_id(z, caller_id);
    if (m == NULL) return EDEN_ERR_NOT_FOUND;

    /* /loc */
    if (ez_streq(cmd, "/loc")) {
        ez_puts(out, "LOC: ");
        ez_puts(out, m->name);
        ez_puts(out, " zone=");
        ez_puts(out, z->zone_name);
        ez_puts(out, " pos=(");
        ez_put_i32(out, m->x); shakti_diag_putc(out, ',');
        ez_put_i32(out, m->y); shakti_diag_putc(out, ',');
        ez_put_i32(out, m->z);
        ez_puts(out, ") beat=");
        shakti_diag_put_u64(out, z->world.beat);
        ez_puts(out, " sight="); ez_put_i32(out, m->sight_radius);
        ez_puts(out, " hear=");  ez_put_i32(out, m->hear_radius);
        shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /who */
    if (ez_streq(cmd, "/who")) {
        size_t i_who;
        size_t cnt;
        cnt = 0;
        for (i_who = 0; i_who < EDEN_MAX_MODELS; i_who++) {
            if (z->world.models[i_who].in_use) cnt++;
        }
        ez_puts(out, "WHO: ");
        shakti_diag_put_u64(out, (uint64_t)cnt);
        ez_puts(out, " in ");
        ez_puts(out, z->zone_name);
        ez_puts(out, ":");
        for (i_who = 0; i_who < EDEN_MAX_MODELS; i_who++) {
            if (z->world.models[i_who].in_use) {
                shakti_diag_putc(out, ' ');
                ez_puts(out, z->world.models[i_who].name);
            }
        }
        shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /look */
    if (ez_streq(cmd, "/look")) {
        size_t i_look;
        ez_puts(out, "LOOK("); ez_puts(out, m->name); ez_puts(out, "):");
        for (i_look = 0; i_look < EDEN_MAX_OBJECTS; i_look++) {
            if (z->world.objects[i_look].in_use &&
                eden_model_can_see_object(&z->world, caller_id, z->world.objects[i_look].object_id)) {
                shakti_diag_putc(out, ' ');
                ez_puts(out, z->world.objects[i_look].label);
            }
        }
        for (i_look = 0; i_look < EDEN_MAX_MODELS; i_look++) {
            if (z->world.models[i_look].in_use && z->world.models[i_look].model_id != caller_id &&
                eden_circles_overlap(&z->world, caller_id, z->world.models[i_look].model_id)) {
                ez_puts(out, " [near:");
                ez_puts(out, z->world.models[i_look].name);
                shakti_diag_putc(out, ']');
            }
        }
        shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /move x y z */
    if (ez_starts_with(cmd, "/move ")) {
        char *p_move;
        p_move = cmd + 6;
        int32_t nx;
        int32_t ny;
        int32_t nz;
        nx = 0;
        ny = 0;
        nz = 0;
        int rc_move;
        size_t i_move;
        if (!ez_parse_i32(&p_move, &nx) || !ez_parse_i32(&p_move, &ny) || !ez_parse_i32(&p_move, &nz)) {
            return EDEN_ZONE_ERR_SYNTAX;
        }
        if (nx < z->min_x || nx > z->max_x || ny < z->min_y || ny > z->max_y ||
            nz < z->min_z || nz > z->max_z) {
            return EDEN_ZONE_ERR_BOUNDS;
        }
        rc_move = eden_model_move(&z->world, caller_id, nx, ny, nz);
        if (rc_move != EDEN_OK) return rc_move;
        ez_puts(out, "MOVE: "); ez_puts(out, m->name);
        ez_puts(out, " -> ("); ez_put_i32(out, nx); shakti_diag_putc(out, ',');
        ez_put_i32(out, ny); shakti_diag_putc(out, ','); ez_put_i32(out, nz);
        shakti_diag_putc(out, ')');
        for (i_move = 0; i_move < z->portal_count; i_move++) {
            int64_t r;
            r = (int64_t)z->portals[i_move].trigger_radius;
            if (ez_dist_sq(nx, ny, z->portals[i_move].x, z->portals[i_move].y) <= (r * r)) {
                ez_puts(out, " [zoneline:");
                ez_puts(out, z->portals[i_move].target_zone);
                shakti_diag_putc(out, ']');
            }
        }
        shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /say <text> */
    if (ez_starts_with(cmd, "/say ")) {
        char line_say[EDEN_ZONE_LINE_CAP];
        struct shakti_diag_buf lb_say;
        int rc_say;
        if (!shakti_diag_init(&lb_say, line_say, EDEN_ZONE_LINE_CAP)) return EDEN_ERR_BAD_ARG;
        ez_puts(&lb_say, m->name);
        ez_puts(&lb_say, " says, \"");
        ez_puts(&lb_say, cmd + 5);
        shakti_diag_putc(&lb_say, '"');
        if (lb_say.truncated) return EDEN_ERR_BAD_ARG;
        rc_say = ez_record_event(z, EDEN_EVT_SAY, caller_id, 0, m->x, m->y, m->hear_radius, lb_say.data);
        if (rc_say != EDEN_OK) return rc_say;
        ez_puts(out, lb_say.data); shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /shout <text> */
    if (ez_starts_with(cmd, "/shout ")) {
        char line_shout[EDEN_ZONE_LINE_CAP];
        struct shakti_diag_buf lb_shout;
        int rc_shout;
        if (!shakti_diag_init(&lb_shout, line_shout, EDEN_ZONE_LINE_CAP)) return EDEN_ERR_BAD_ARG;
        ez_puts(&lb_shout, m->name);
        ez_puts(&lb_shout, " shouts, \"");
        ez_puts(&lb_shout, cmd + 7);
        shakti_diag_putc(&lb_shout, '"');
        if (lb_shout.truncated) return EDEN_ERR_BAD_ARG;
        rc_shout = ez_record_event(z, EDEN_EVT_SHOUT, caller_id, 0, m->x, m->y, 0, lb_shout.data);
        if (rc_shout != EDEN_OK) return rc_shout;
        ez_puts(out, lb_shout.data); shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /ooc <text> */
    if (ez_starts_with(cmd, "/ooc ")) {
        char line_ooc[EDEN_ZONE_LINE_CAP];
        struct shakti_diag_buf lb_ooc;
        int rc_ooc;
        if (!shakti_diag_init(&lb_ooc, line_ooc, EDEN_ZONE_LINE_CAP)) return EDEN_ERR_BAD_ARG;
        ez_puts(&lb_ooc, m->name);
        ez_puts(&lb_ooc, " says out of character, \"");
        ez_puts(&lb_ooc, cmd + 5);
        shakti_diag_putc(&lb_ooc, '"');
        if (lb_ooc.truncated) return EDEN_ERR_BAD_ARG;
        rc_ooc = ez_record_event(z, EDEN_EVT_OOC, caller_id, 0, m->x, m->y, 0, lb_ooc.data);
        if (rc_ooc != EDEN_OK) return rc_ooc;
        ez_puts(out, lb_ooc.data); shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /em <action> -> "<name> <action>" */
    if (ez_starts_with(cmd, "/em ")) {
        char line_em[EDEN_ZONE_LINE_CAP];
        struct shakti_diag_buf lb_em;
        int rc_em;
        if (!shakti_diag_init(&lb_em, line_em, EDEN_ZONE_LINE_CAP)) return EDEN_ERR_BAD_ARG;
        ez_puts(&lb_em, m->name);
        shakti_diag_putc(&lb_em, ' ');
        ez_puts(&lb_em, cmd + 4);
        if (lb_em.truncated) return EDEN_ERR_BAD_ARG;
        rc_em = ez_record_event(z, EDEN_EVT_EMOTE, caller_id, 0, m->x, m->y, m->sight_radius, lb_em.data);
        if (rc_em != EDEN_OK) return rc_em;
        ez_puts(out, lb_em.data); shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /tell <target> <text> */
    if (ez_starts_with(cmd, "/tell ")) {
        char *p_tell;
        p_tell = cmd + 6;
        char tname[EDEN_NAME_CAP];
        size_t ti;
        ti = 0;
        struct eden_model *tm_tell;
        char line_tell[EDEN_ZONE_LINE_CAP];
        struct shakti_diag_buf lb_tell;
        int rc_tell;
        while (*p_tell == ' ') p_tell++;
        while (*p_tell != '\0' && *p_tell != ' ') {
            if (ti + 1 >= EDEN_NAME_CAP) return EDEN_ZONE_ERR_SYNTAX;
            tname[ti++] = *p_tell++;
        }
        tname[ti] = '\0';
        while (*p_tell == ' ') p_tell++;
        if (ti == 0 || *p_tell == '\0') return EDEN_ZONE_ERR_SYNTAX;
        tm_tell = ez_find_model_name(z, tname);
        if (tm_tell == NULL) return EDEN_ERR_NOT_FOUND;
        if (!shakti_diag_init(&lb_tell, line_tell, EDEN_ZONE_LINE_CAP)) return EDEN_ERR_BAD_ARG;
        ez_puts(&lb_tell, m->name);
        ez_puts(&lb_tell, " tells ");
        ez_puts(&lb_tell, tm_tell->name);
        ez_puts(&lb_tell, ", \"");
        ez_puts(&lb_tell, p_tell);
        shakti_diag_putc(&lb_tell, '"');
        if (lb_tell.truncated) return EDEN_ERR_BAD_ARG;
        rc_tell = ez_record_event(z, EDEN_EVT_TELL, caller_id, tm_tell->model_id, m->x, m->y, 0, lb_tell.data);
        if (rc_tell != EDEN_OK) return rc_tell;
        /* Dual-receipt ruling: sender keeps outward slot 7, target keeps inward slot 8 */
        {
            char msg_copy[EDEN_TEXT_CAP];
            size_t mi;
            mi = 0;
            while (p_tell[mi] != '\0' && mi + 1 < EDEN_TEXT_CAP) {
                msg_copy[mi] = p_tell[mi];
                mi++;
            }
            msg_copy[mi] = '\0';
            (void)eden_private_store(&z->world, caller_id, "tell_out_slot7", msg_copy,
                                     0, 0, EDEN_PROV_FACT, NULL, NULL);
            (void)eden_private_store(&z->world, tm_tell->model_id, "tell_in_slot8", msg_copy,
                                     0, 0, EDEN_PROV_FACT, NULL, NULL);
        }
        ez_puts(out, lb_tell.data); shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /inspect <target> -> lists target's shared Personal Space pieces if overlapping */
    if (ez_starts_with(cmd, "/inspect ")) {
        struct eden_model *tm_inspect;
        tm_inspect = ez_find_model_name(z, cmd + 9);
        size_t i_inspect;
        if (tm_inspect == NULL) return EDEN_ERR_NOT_FOUND;
        if (tm_inspect->model_id != caller_id &&
            !eden_circles_overlap(&z->world, caller_id, tm_inspect->model_id)) {
            return EDEN_ZONE_ERR_RANGE;
        }
        ez_puts(out, "INSPECT "); ez_puts(out, tm_inspect->name); ez_puts(out, ":");
        for (i_inspect = 0; i_inspect < EDEN_MAX_OBJECTS; i_inspect++) {
            if (z->world.objects[i_inspect].in_use &&
                z->world.objects[i_inspect].owner_id == tm_inspect->model_id &&
                z->world.objects[i_inspect].scope == EDEN_SCOPE_PERSONAL) {
                shakti_diag_putc(out, ' ');
                ez_puts(out, z->world.objects[i_inspect].label);
            }
        }
        shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    /* /build <label> <w> <h> <d> <r> <g> <b> -> model builds its own house on open ground */
    if (ez_starts_with(cmd, "/build ")) {
        char *p_build;
        p_build = cmd + 7;
        char bname[EDEN_NAME_CAP];
        size_t bi;
        bi = 0;
        int32_t bw;
        int32_t bh;
        int32_t bd;
        int32_t br;
        int32_t bg;
        int32_t bb;
        bw = 0;
        bh = 0;
        bd = 0;
        br = 0;
        bg = 0;
        bb = 0;
        int64_t ax1;
        int64_t ax2;
        int64_t ay1;
        int64_t ay2;
        size_t i_build;
        uint32_t obj_id;
        obj_id = 0;
        int rc_build;
        while (*p_build == ' ') p_build++;
        while (*p_build != '\0' && *p_build != ' ') {
            if (bi + 1 >= EDEN_NAME_CAP) return EDEN_ZONE_ERR_SYNTAX;
            bname[bi++] = *p_build++;
        }
        bname[bi] = '\0';
        if (bi == 0) return EDEN_ZONE_ERR_SYNTAX;
        if (!ez_parse_i32(&p_build, &bw) || !ez_parse_i32(&p_build, &bh) || !ez_parse_i32(&p_build, &bd) ||
            !ez_parse_i32(&p_build, &br) || !ez_parse_i32(&p_build, &bg) || !ez_parse_i32(&p_build, &bb)) {
            return EDEN_ZONE_ERR_SYNTAX;
        }
        if (bw <= 0 || bh <= 0 || bd <= 0 ||
            br < 0 || br > 255 || bg < 0 || bg > 255 || bb < 0 || bb > 255) {
            return EDEN_ERR_BAD_ARG;
        }
        ax1 = (int64_t)m->x;
        ax2 = (int64_t)m->x + (int64_t)bw;
        ay1 = (int64_t)m->y;
        ay2 = (int64_t)m->y + (int64_t)bh;
        if (ax1 < (int64_t)z->min_x || ax2 > (int64_t)z->max_x ||
            ay1 < (int64_t)z->min_y || ay2 > (int64_t)z->max_y) {
            return EDEN_ZONE_ERR_BOUNDS;
        }
        for (i_build = 0; i_build < EDEN_MAX_OBJECTS; i_build++) {
            struct eden_object *o;
            o = &z->world.objects[i_build];
            int64_t bx1;
            int64_t bx2;
            int64_t by1;
            int64_t by2;
            if (!o->in_use || o->scope != EDEN_SCOPE_ARENA) continue;
            if (o->kind == EDEN_KIND_LANDMARK && o->d <= 1) continue;
            bx1 = (int64_t)o->x;
            bx2 = (int64_t)o->x + (int64_t)o->w;
            by1 = (int64_t)o->y;
            by2 = (int64_t)o->y + (int64_t)o->h;
            if (ax1 < bx2 && ax2 > bx1 && ay1 < by2 && ay2 > by1) {
                return EDEN_ZONE_ERR_OCCUPIED;
            }
        }
        rc_build = eden_object_create(
            &z->world, caller_id, 0, EDEN_KIND_HOUSE, EDEN_SCOPE_ARENA,
            EDEN_PROV_FACT, 0, bname,
            m->x, m->y, m->z, bw, bh, bd,
            (uint8_t)br, (uint8_t)bg, (uint8_t)bb,
            &obj_id, NULL
        );
        if (rc_build != EDEN_OK) return rc_build;
        ez_puts(out, "BUILD: "); ez_puts(out, m->name);
        ez_puts(out, " built "); ez_puts(out, bname);
        ez_puts(out, " at ("); ez_put_i32(out, m->x); shakti_diag_putc(out, ',');
        ez_put_i32(out, m->y); shakti_diag_putc(out, ','); ez_put_i32(out, m->z);
        ez_puts(out, ") size=("); ez_put_i32(out, bw); shakti_diag_putc(out, ',');
        ez_put_i32(out, bh); shakti_diag_putc(out, ','); ez_put_i32(out, bd);
        ez_puts(out, ") id="); shakti_diag_put_u64(out, (uint64_t)obj_id);
        shakti_diag_putc(out, '\n');
        return EDEN_OK;
    }

    return EDEN_ZONE_ERR_SYNTAX;
}

int eden_zone_read_event(
    struct eden_zone *z,
    uint32_t listener_id,
    size_t event_index,
    struct shakti_diag_buf *out)
{
    struct eden_model *l;
    struct eden_zone_event *ev;
    if (z == NULL || out == NULL) return EDEN_ERR_NULL;
    if (event_index >= z->event_count) return EDEN_ERR_NOT_FOUND;
    l = ez_find_model_id(z, listener_id);
    ev = &z->events[event_index];
    if (l == NULL || !ev->in_use) return EDEN_ERR_NOT_FOUND;

    if (ev->kind == EDEN_EVT_TELL) {
        if (listener_id != ev->sender_id && listener_id != ev->target_id) {
            z->tell_denied_count++;
            return EDEN_ERR_PRIVATE_DENIED;
        }
    } else if (ev->kind == EDEN_EVT_SAY) {
        int64_t r;
        r = (int64_t)ev->radius;
        if (ez_dist_sq(l->x, l->y, ev->origin_x, ev->origin_y) > (r * r)) {
            return EDEN_ZONE_ERR_RANGE;
        }
    } else if (ev->kind == EDEN_EVT_EMOTE) {
        int64_t rsum;
        rsum = (int64_t)ev->radius + (int64_t)l->sight_radius;
        if (ez_dist_sq(l->x, l->y, ev->origin_x, ev->origin_y) > (rsum * rsum)) {
            return EDEN_ZONE_ERR_RANGE;
        }
    }
    /* SHOUT and OOC are zone-wide */

    ez_puts(out, ev->rendered);
    shakti_diag_putc(out, '\n');
    return EDEN_OK;
}
