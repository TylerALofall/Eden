/* handoff.c - KCT port of SECTION-N/handoff.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 5 (stdio.h/string.h, FILE*, NULL).
 * Ported to KCT C99: sys_open/sys_read/sys_write/sys_close, flags 193 for bundle, zero heap.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"

#define LIST_CAP 262144
#define IO_CAP 4096

char arg1[4096];
char arg2[64];
char arg3[4096];
char list_buf[LIST_CAP];
char io_buf[IO_CAP];
char path_buf[1024];
char num_r[32];
char num_b[32];
long bfd;
long has_bundle;

long slen(char *s) { long n; n = 0; while (s[n]) n = n + 1; return n; }
long streq(char *a, char *b) { long i; i = 0; while (a[i] && a[i] == b[i]) i = i + 1; return a[i] == b[i]; }
void wall(long fd, char *p, long n) { long k; while (n > 0) { k = sys_write(fd, p, n); if (k <= 0) return; p = p + k; n = n - k; } }
void out_s(char *s) { wall(1, s, slen(s)); }
void err_s(char *s) { wall(2, s, slen(s)); }
void fmt_u(long v, char *d) {
    long i; long j;
    if (v == 0) { d[0] = 48; d[1] = 0; return; }
    i = 0; while (v > 0) { num_r[i] = 48 + (v % 10); v = v / 10; i = i + 1; }
    j = 0; while (i > 0) { i = i - 1; d[j] = num_r[i]; j = j + 1; } d[j] = 0;
}
void out_u(long v) { fmt_u(v, num_b); out_s(num_b); }
void out_pad_l(char *s, long w) { long i; out_s(s); i = slen(s); while (i < w) { out_s(" "); i = i + 1; } }
void out_pad_r(char *s, long w) { long i; i = slen(s); while (i < w) { out_s(" "); i = i + 1; } out_s(s); }
void bun_s(char *s) { wall(bfd, s, slen(s)); }
void bun_u(long v) { fmt_u(v, num_b); bun_s(num_b); }

long measure(char *path, long *bytes, long *lines) {
    long fd; long k; long i; long b; long l;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return 0;
    b = 0; l = 0;
    while (1) {
        k = sys_read(fd, io_buf, IO_CAP);
        if (k < 0) { sys_close(fd); return 0; }
        if (k == 0) break;
        b = b + k;
        i = 0; while (i < k) { if (io_buf[i] == 10) l = l + 1; i = i + 1; }
    }
    sys_close(fd);
    *bytes = b; *lines = l;
    return 1;
}

long copy_into(char *path) {
    long fd; long k;
    fd = sys_open(path, 0, 0);
    if (fd < 0) return 0;
    while (1) {
        k = sys_read(fd, io_buf, IO_CAP);
        if (k <= 0) break;
        wall(bfd, io_buf, k);
    }
    sys_close(fd);
    return 1;
}

int main(void) {
    struct kct_obj o; long argc; long lfd; long tot; long k; long pos; long ls; long le;
    long tab; long ws; long plen; long i; long bytes; long lines;
    long present; long missing; long tbytes; long tlines;

    argc = kct_argc();
    if (argc != 2 && argc != 4) { err_s("usage: handoff <list-file> [--bundle <out-file>]\n"); return 2; }
    o.base = arg1; o.cap = 4096; if (kct_arg(1, &o) <= 0) return 2;
    has_bundle = 0; bfd = -1;
    if (argc == 4) {
        o.base = arg2; o.cap = 64; if (kct_arg(2, &o) <= 0) return 2;
        if (!streq(arg2, "--bundle")) { err_s("second option must be --bundle\n"); return 2; }
        o.base = arg3; o.cap = 4096; if (kct_arg(3, &o) <= 0) return 2;
        bfd = sys_open(arg3, 193, 420);
        if (bfd < 0) { err_s("cannot write bundle (exists or bad path)\n"); return 3; }
        has_bundle = 1;
    }

    lfd = sys_open(arg1, 0, 0);
    if (lfd < 0) { if (has_bundle) sys_close(bfd); err_s("cannot read list\n"); return 3; }
    tot = 0;
    while (tot < LIST_CAP - 1) {
        k = sys_read(lfd, list_buf + tot, (LIST_CAP - 1) - tot);
        if (k <= 0) break;
        tot = tot + k;
    }
    sys_close(lfd);

    present = 0; missing = 0; tbytes = 0; tlines = 0;
    out_s("\n  "); out_pad_l("FILE", 42); out_s(" "); out_pad_r("BYTES", 8); out_s(" "); out_pad_r("LINES", 7); out_s("  WHAT IT IS FOR\n");

    pos = 0;
    while (pos < tot) {
        ls = pos;
        while (pos < tot && list_buf[pos] != 10) pos = pos + 1;
        le = pos;
        if (pos < tot) pos = pos + 1;
        if (le == ls) { out_s("\n"); continue; }
        if (list_buf[ls] == 35) {
            out_s("\n  "); wall(1, list_buf + ls + 1, le - ls - 1); out_s("\n");
            continue;
        }
        tab = ls;
        while (tab < le && list_buf[tab] != 9) tab = tab + 1;
        plen = tab - ls;
        if (plen >= 1024) { out_s("  PATH TOO LONG, skipped\n"); missing = missing + 1; continue; }
        i = 0; while (i < plen) { path_buf[i] = list_buf[ls + i]; i = i + 1; }
        path_buf[plen] = 0;
        ws = tab;
        if (tab < le) {
            ws = tab + 1;
            while (ws < le && (list_buf[ws] == 9 || list_buf[ws] == 32)) ws = ws + 1;
        }

        if (!measure(path_buf, &bytes, &lines)) {
            out_s("  "); out_pad_l(path_buf, 42); out_s("        -       -  *** MISSING ***  ");
            if (ws < le) wall(1, list_buf + ws, le - ws);
            out_s("\n");
            missing = missing + 1;
            continue;
        }
        present = present + 1; tbytes = tbytes + bytes; tlines = tlines + lines;
        out_s("  "); out_pad_l(path_buf, 42); out_s(" ");
        fmt_u(bytes, num_b); out_pad_r(num_b, 8); out_s(" ");
        fmt_u(lines, num_b); out_pad_r(num_b, 7); out_s("  ");
        if (ws < le) wall(1, list_buf + ws, le - ws);
        out_s("\n");

        if (has_bundle) {
            bun_s("\n\n===============================================================\n");
            bun_s("=== "); bun_s(path_buf); bun_s("\n");
            bun_s("=== "); if (ws < le) wall(bfd, list_buf + ws, le - ws); bun_s("\n");
            bun_s("=== "); bun_u(bytes); bun_s(" bytes, "); bun_u(lines); bun_s(" lines\n");
            bun_s("===============================================================\n\n");
            if (!copy_into(path_buf)) bun_s("[could not be read back]\n");
        }
    }

    out_s("\n  present: "); out_u(present); out_s("   missing: "); out_u(missing);
    out_s("   total: "); out_u(tbytes); out_s(" bytes, "); out_u(tlines); out_s(" lines\n");
    if (has_bundle) { sys_close(bfd); out_s("  bundle written: "); out_s(arg3); out_s("\n"); }
    if (missing > 0) { out_s("\n  handoff INCOMPLETE.\n"); return 1; }
    out_s("\n  handoff complete: every listed file is present.\n");
    return 0;
}
