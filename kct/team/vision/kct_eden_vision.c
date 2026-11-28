/* Read-only Eden page producer. KCT x86-64, no heap, floating point or host helpers. */
struct kct_obj {
    char *base;
    long cap;
};

long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buffer, long count);
long sys_write(long fd, char *buffer, long count);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"
#include "kct_eden_view_rows.c"
#include "kct_eden_view_paint.c"
#include "kct_eden_view_panel.c"

char ev_path[1024];
char ev_report[EV_CAP];
char ev_receipt[256];
char *ev_out;
long ev_out_cap;
long ev_used;

long ev_read(char *path)
{
    long fd;
    long n;
    char extra[1];
    fd = sys_open(path, O_RDONLY, 0);
    if (fd < 0) return 0;
    ev_size = 0;
    while (ev_size < EV_CAP) {
        n = sys_read(fd, ev_input + ev_size, EV_CAP - ev_size);
        if (n <= 0) {
            if (sys_close(fd) < 0) return 0;
            return n == 0;
        }
        ev_size = ev_size + n;
    }
    n = sys_read(fd, extra, 1);
    if (sys_close(fd) < 0) return 0;
    return n == 0;
}

long ev_write(long fd, char *buf, long n)
{
    long k;
    while (n > 0) {
        k = sys_write(fd, buf, n);
        if (k <= 0) return 0;
        buf = buf + k;
        n = n - k;
    }
    return 1;
}

long ev_save(char *path, char *buf, long n)
{
    long fd;
    long ok;
    fd = sys_open(path, O_WRONLY | O_CREAT | O_EXCL, 420);
    if (fd < 0) return 0;
    ok = ev_write(fd, buf, n);
    if (sys_close(fd) < 0) return 0;
    return ok;
}

void ev_buffer(char *buf, long cap)
{
    ev_out = buf;
    ev_out_cap = cap;
    ev_used = 0;
}

void ev_put(long ch)
{
    if (ev_used == ev_out_cap) { ev_bad = 1; return; }
    ev_out[ev_used] = (char)ch;
    ev_used++;
}

void ev_puts(char *s)
{
    while (*s) { ev_put(*s); s++; }
}

void ev_dec(long n)
{
    if (n < 0) { ev_put(45); n = -n; }
    if (n >= 10) ev_dec(n / 10);
    ev_put(48 + n % 10);
}

void ev_words(char *label, char *word)
{
    ev_puts(label);
    ev_puts(word);
    ev_put(10);
}

void ev_report_place(struct ev_place *p)
{
    struct ev_item *m;
    m = &ev_items[p->item];
    ev_puts(m->name);
    ev_puts(". Placement "); ev_puts(p->id);
    ev_puts(". Item "); ev_puts(m->id);
    if (p->detail) ev_puts(". Near");
    else ev_puts(". Horizon");
    ev_puts(". XYZ "); ev_dec(p->x); ev_put(32); ev_dec(p->y); ev_put(32); ev_dec(p->z);
    ev_puts(". Size "); ev_dec(m->w / 100); ev_put(32); ev_dec(m->d / 100); ev_put(32); ev_dec(m->h / 100);
    ev_puts(" feet. Facing "); ev_dec(p->face);
    ev_puts(". Pose ");
    if (p->motion == 1) ev_puts("travel");
    else if (p->motion == 2) ev_puts("flight");
    else ev_puts("rest");
    ev_puts(". Image "); ev_puts(m->image);
    ev_puts(". Script "); ev_puts(m->script);
    ev_puts(".\n");
}

void ev_describe(void)
{
    long i;
    ev_buffer(ev_report, EV_CAP);
    ev_words("P02 Eden Vision. Zone ", ev_zone);
    ev_words("Snapshot ", ev_snapshot);
    ev_words("Epoch ", ev_epoch);
    ev_puts("Beat "); ev_dec(ev_beat); ev_puts(". Sight slot "); ev_dec(ev_slot); ev_puts(" of 0 through 31.\n");
    ev_words("Observer ", ev_observer);
    ev_puts("Camera XYZ "); ev_dec(ev_x); ev_put(32); ev_dec(ev_y); ev_put(32); ev_dec(ev_z);
    ev_puts(". Heading "); ev_dec(ev_head);
    ev_puts(". Near "); ev_dec(ev_near); ev_puts(". Horizon "); ev_dec(ev_far); ev_puts(".\n");
    ev_puts("XYZ and ranges use 100 substeps per foot. Radar is north up.\n");
    ev_words("M02 Audio beat reference ", ev_audio);
    ev_words("M02 Text reference ", ev_text);
    ev_words("M02 Context reference ", ev_context);
    ev_words("M02 Scent reference ", ev_scent);
    ev_puts("Visible placements "); ev_dec(ev_visible); ev_puts(".\n");
    for (i = 0; i < ev_np; i++) {
        if (ev_places[i].seen) ev_report_place(&ev_places[i]);
    }
}

void ev_digest(char *label, char *data, long n)
{
    char digest[32];
    char *hex;
    long i;
    long v;
    hex = "0123456789abcdef";
    ev_puts(label);
    kct_sha256(data, n, digest);
    for (i = 0; i < 32; i++) {
        v = digest[i] & 255;
        ev_put(hex[v >> 4]);
        ev_put(hex[v & 15]);
    }
    ev_put(10);
}

int main(void)
{
    struct kct_obj arg;
    long report_size;
    if (kct_argc() != 5) {
        ev_write(2, "usage: eden_vision packet frame.ppm frame.txt frame.receipt\n", 59);
        return 1;
    }
    arg.base = ev_path;
    arg.cap = 1024;
    if (kct_arg(1, &arg) <= 0 || !ev_read(ev_path)) return 2;
    if (!ev_parse()) {
        ev_buffer(ev_receipt, 256);
        ev_puts("EDEN_VIEW refused at line ");
        ev_dec(ev_line);
        ev_put(10);
        ev_write(2, ev_receipt, ev_used);
        return 3;
    }
    ev_scene();
    ev_panel();
    ev_describe();
    if (ev_bad) return 4;
    report_size = ev_used;
    ev_buffer(ev_receipt, 256);
    ev_puts("EDEN_VIEW_RECEIPT 1\n");
    ev_digest("input ", ev_input, ev_size);
    ev_digest("ppm ", ev_ppm, EV_PPM_BYTES);
    ev_digest("text ", ev_report, report_size);
    if (ev_bad) return 4;
    if (kct_arg(2, &arg) <= 0 || !ev_save(ev_path, ev_ppm, EV_PPM_BYTES)) return 5;
    if (kct_arg(3, &arg) <= 0 || !ev_save(ev_path, ev_report, report_size)) return 5;
    if (kct_arg(4, &arg) <= 0 || !ev_save(ev_path, ev_receipt, ev_used)) return 5;
    if (!ev_write(1, "EDEN_VIEW PASS\n", 15)) return 5;
    return 0;
}
