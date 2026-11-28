/* Eden Vision 1 reads one already-admitted camera packet. */
#define EV_CAP 1048576
#define EV_ROWS 8192
#define EV_KEYS 16384

struct ev_item {
    char id[32];
    char name[32];
    char image[65];
    char script[65];
    long kind;
    long w;
    long d;
    long h;
    long rgb;
    long first;
    long last;
};

struct ev_place {
    char id[32];
    long item;
    long x;
    long y;
    long z;
    long face;
    long motion;
    long detail;
    long seen;
};

struct ev_part {
    long x0;
    long y0;
    long z0;
    long x1;
    long y1;
    long z1;
    long rgb;
    long close;
    long rise;
    long next;
};

struct ev_item ev_items[EV_ROWS];
struct ev_place ev_places[EV_ROWS];
struct ev_part ev_parts[32768];
long ev_item_keys[EV_KEYS];
long ev_place_keys[EV_KEYS];
long ev_ni;
long ev_np;
long ev_part_count;
char ev_input[EV_CAP];
long ev_size;
long ev_at;
long ev_line_end;
long ev_line;
long ev_bad;
char ev_zone[32];
char ev_snapshot[65];
char ev_epoch[32];
char ev_observer[32];
char ev_audio[65];
char ev_text[65];
char ev_context[65];
char ev_scent[65];
long ev_beat;
long ev_slot;
long ev_x;
long ev_y;
long ev_z;
long ev_head;
long ev_scale;
long ev_near;
long ev_far;

long ev_eq(char *a, char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

long ev_id_char(long c)
{
    return (c >= 48 && c <= 57) || (c >= 65 && c <= 90) ||
           (c >= 97 && c <= 122) || c == 95 || c == 45 ||
           c == 46 || c == 47;
}

void ev_word(char *dst, long cap)
{
    long n;
    long c;
    n = 0;
    while (ev_at < ev_line_end && ev_input[ev_at] == 32) ev_at++;
    while (ev_at < ev_line_end && ev_input[ev_at] != 32) {
        c = ev_input[ev_at];
        if (n >= cap - 1 || !ev_id_char(c)) {
            ev_bad = 1;
            break;
        }
        dst[n] = c;
        n++;
        ev_at++;
    }
    dst[n] = 0;
    if (n == 0) ev_bad = 1;
}

long ev_number(long low, long high)
{
    char s[16];
    long i;
    long v;
    long sign;
    ev_word(s, 16);
    i = 0;
    v = 0;
    sign = 1;
    if (s[0] == 45) { i++; sign = -1; }
    if (s[i] == 0) ev_bad = 1;
    while (s[i] && !ev_bad) {
        if (s[i] < 48 || s[i] > 57 || v > 100000000) {
            ev_bad = 1;
        } else v = 10 * v + s[i] - 48;
        i++;
    }
    v = sign * v;
    if (v < low || v > high) ev_bad = 1;
    return v;
}

long ev_color(void)
{
    char s[7];
    long n;
    long i;
    long c;
    ev_word(s, 7);
    i = 0;
    n = 0;
    while (s[i] && !ev_bad) {
        c = s[i];
        if (c >= 48 && c <= 57) c = c - 48;
        else if (c >= 97 && c <= 102) c = c - 87;
        else ev_bad = 1;
        n = n * 16 + c;
        i++;
    }
    if (i != 6) ev_bad = 1;
    return n;
}

long ev_key(char *s)
{
    long h;
    h = 0;
    while (*s) { h = (31 * h + *s) % EV_KEYS; s++; }
    return h;
}

long ev_item_key(char *id)
{
    long k;
    long n;
    k = ev_key(id);
    n = ev_item_keys[k];
    while (n && !ev_eq(id, ev_items[n - 1].id)) {
        k = (k + 1) % EV_KEYS;
        n = ev_item_keys[k];
    }
    return k;
}

long ev_place_key(char *id)
{
    long k;
    long n;
    k = ev_key(id);
    n = ev_place_keys[k];
    while (n && !ev_eq(id, ev_places[n - 1].id)) {
        k = (k + 1) % EV_KEYS;
        n = ev_place_keys[k];
    }
    return k;
}

long ev_read_kind(void)
{
    char s[16];
    ev_word(s, 16);
    if (ev_eq(s, "block")) return 0;
    if (ev_eq(s, "tree")) return 1;
    if (ev_eq(s, "house")) return 2;
    if (ev_eq(s, "gate")) return 3;
    if (ev_eq(s, "flowers")) return 4;
    if (ev_eq(s, "snail")) return 5;
    if (ev_eq(s, "dragon")) return 6;
    if (ev_eq(s, "path")) return 7;
    if (ev_eq(s, "water")) return 8;
    if (ev_eq(s, "person")) return 9;
    ev_bad = 1;
    return 0;
}

void ev_read_item(void)
{
    struct ev_item *m;
    long k;
    if (ev_ni == EV_ROWS) { ev_bad = 1; return; }
    m = &ev_items[ev_ni];
    ev_word(m->id, 32);
    m->kind = ev_read_kind();
    m->w = ev_number(1, 1000) * 100;
    m->d = ev_number(1, 1000) * 100;
    m->h = ev_number(1, 1000) * 100;
    m->rgb = ev_color();
    ev_word(m->image, 65);
    ev_word(m->script, 65);
    ev_word(m->name, 32);
    if (ev_bad) return;
    k = ev_item_key(m->id);
    if (ev_item_keys[k] || ev_eq(m->id, "-")) { ev_bad = 1; return; }
    ev_ni++;
    ev_item_keys[k] = ev_ni;
}

void ev_read_place(void)
{
    struct ev_place *p;
    char word[32];
    long k;
    if (ev_np == EV_ROWS) { ev_bad = 1; return; }
    p = &ev_places[ev_np];
    ev_word(p->id, 32);
    ev_word(word, 32);
    p->item = ev_item_keys[ev_item_key(word)] - 1;
    p->x = ev_number(-2000000, 2000000);
    p->y = ev_number(-2000000, 2000000);
    p->z = ev_number(-2000000, 2000000);
    p->face = ev_number(0, 3);
    ev_word(word, 32);
    if (ev_eq(word, "rest")) p->motion = 0;
    else if (ev_eq(word, "travel")) p->motion = 1;
    else if (ev_eq(word, "flight")) p->motion = 2;
    else ev_bad = 1;
    if (ev_bad) return;
    k = ev_place_key(p->id);
    if (p->item < 0 || ev_place_keys[k] || ev_eq(p->id, "-")) {
        ev_bad = 1;
        return;
    }
    ev_np++;
    ev_place_keys[k] = ev_np;
}

void ev_read_part(void)
{
    char word[32];
    struct ev_item *m;
    struct ev_part *p;
    long k;
    if (ev_part_count == 32768) { ev_bad = 1; return; }
    ev_word(word, 32);
    k = ev_item_keys[ev_item_key(word)];
    if (!k) { ev_bad = 1; return; }
    m = &ev_items[k - 1];
    p = &ev_parts[ev_part_count];
    p->x0 = ev_number(0, 999); p->y0 = ev_number(0, 999); p->z0 = ev_number(0, 999);
    p->x1 = ev_number(1, 1000); p->y1 = ev_number(1, 1000); p->z1 = ev_number(1, 1000);
    p->rgb = ev_color();
    p->close = ev_number(0, 1);
    p->rise = ev_number(-999, 999);
    if (p->x0 >= p->x1 || p->y0 >= p->y1 || p->z0 >= p->z1 ||
        p->z0 + p->rise < 0 || p->z1 + p->rise > 1000) ev_bad = 1;
    if (ev_bad) return;
    ev_part_count++;
    if (m->last) ev_parts[m->last - 1].next = ev_part_count;
    else m->first = ev_part_count;
    m->last = ev_part_count;
}

void ev_header(char *kind)
{
    if (ev_line == 1 && ev_eq(kind, "EDEN_VIEW")) {
        ev_number(1, 1);
    } else if (ev_line == 2 && ev_eq(kind, "FRAME")) {
        ev_word(ev_zone, 32);
        ev_word(ev_snapshot, 65);
        ev_word(ev_epoch, 32);
        ev_beat = ev_number(0, 999999999);
        ev_slot = ev_number(0, 31);
    } else if (ev_line == 3 && ev_eq(kind, "CAMERA")) {
        ev_word(ev_observer, 32);
        ev_x = ev_number(-2000000, 2000000);
        ev_y = ev_number(-2000000, 2000000);
        ev_z = ev_number(-2000000, 2000000);
        ev_head = ev_number(0, 3);
        ev_scale = ev_number(1, 24);
        ev_near = ev_number(0, 100000);
        ev_far = ev_number(1, 4000000);
        if (ev_near > ev_far) ev_bad = 1;
    } else if (ev_line == 4 && ev_eq(kind, "SENSE")) {
        ev_word(ev_audio, 65);
        ev_word(ev_text, 65);
        ev_word(ev_context, 65);
        ev_word(ev_scent, 65);
    } else ev_bad = 1;
}

long ev_parse(void)
{
    char kind[16];
    while (ev_at < ev_size && !ev_bad) {
        ev_line++;
        ev_line_end = ev_at;
        while (ev_line_end < ev_size && ev_input[ev_line_end] != 10) ev_line_end++;
        if (ev_line_end == ev_size) return 0;
        ev_word(kind, 16);
        if (ev_line <= 4) ev_header(kind);
        else if (ev_eq(kind, "ITEM") && !ev_np) ev_read_item();
        else if (ev_eq(kind, "PART") && !ev_np) ev_read_part();
        else if (ev_eq(kind, "PLACE")) ev_read_place();
        else ev_bad = 1;
        while (ev_at < ev_line_end && ev_input[ev_at] == 32) ev_at++;
        if (ev_at != ev_line_end) ev_bad = 1;
        ev_at = ev_line_end + 1;
    }
    return !ev_bad && ev_line >= 4;
}
