/* unpaste.c - KCT port of SECTION-N/unpaste.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (stdio.h/string.h, struct flow_t, fseek/ftell, snprintf).
 * Ported to KCT C99: static 1MB input buffer for lookahead, flags 193 output, zero heap.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"

#define IN_CAP 1048576

char arg1[4096];
char arg2[4096];
char in_buf[IN_CAP];
char out_path[4096];
char name_buf[128];
char probe[128];
char num_r[32];
char num_b[32];

long f_fd;
long f_depth;
long f_head;
long f_in_blk;
long f_in_lc;
long f_in_str;
long f_in_chr;
long f_prev;
long f_breaks;
long g_paren;

long slen(char *s) { long n; n = 0; while (s[n]) n = n + 1; return n; }
void wall(long fd, char *p, long n) { long k; while (n > 0) { k = sys_write(fd, p, n); if (k <= 0) return; p = p + k; n = n - k; } }
void out_s(char *s) { wall(1, s, slen(s)); }
void err_s(char *s) { wall(2, s, slen(s)); }
void out_u(long v) {
    long i; long j;
    if (v == 0) { out_s("0"); return; }
    i = 0; while (v > 0) { num_r[i] = 48 + (v % 10); v = v / 10; i = i + 1; }
    j = 0; while (i > 0) { i = i - 1; num_b[j] = num_r[i]; j = j + 1; }
    num_b[j] = 0; out_s(num_b);
}
void put_c(long c) { char ch; ch = c; wall(f_fd, &ch, 1); }

void reset_flow(void) {
    f_depth = 0; f_head = 1; f_in_blk = 0; f_in_lc = 0;
    f_in_str = 0; f_in_chr = 0; f_prev = 0; f_breaks = 0; g_paren = 0;
}

void emit_c(long c) {
    long k; long n;
    if (f_head) {
        n = f_depth;
        if (n < 0) n = 0;
        if (c == 125) { if (n > 0) n = n - 1; }
        k = 0;
        while (k < n) { wall(f_fd, "    ", 4); k = k + 1; }
        f_head = 0;
    }
    put_c(c);
    f_prev = c;
}

void newline_c(void) {
    if (f_head) return;
    put_c(10);
    f_head = 1;
    f_breaks = f_breaks + 1;
}

void feed(long c, long nxt) {
    if (f_in_blk) {
        if (f_head && c == 226) return;
        if (c == 42 && nxt == 47) { emit_c(c); return; }
        if (c == 47 && f_prev == 42) { emit_c(c); f_in_blk = 0; newline_c(); return; }
        emit_c(c); return;
    }
    if (f_in_lc) {
        if (c == 10) { f_in_lc = 0; newline_c(); return; }
        emit_c(c); return;
    }
    if (f_in_str) {
        emit_c(c);
        if (c == 34 && f_prev != 92) f_in_str = 0;
        else if (c == 92) f_prev = 0;
        return;
    }
    if (f_in_chr) {
        emit_c(c);
        if (c == 39 && f_prev != 92) f_in_chr = 0;
        else if (c == 92) f_prev = 0;
        return;
    }
    if (c == 47 && nxt == 42) { emit_c(c); f_in_blk = 1; return; }
    if (c == 47 && nxt == 47) { emit_c(c); f_in_lc = 1; return; }
    if (c == 34) { emit_c(c); f_in_str = 1; return; }
    if (c == 39) { emit_c(c); f_in_chr = 1; return; }
    if (c == 35) { newline_c(); emit_c(c); return; }
    if (c == 123) { emit_c(c); f_depth = f_depth + 1; newline_c(); return; }
    if (c == 125) { newline_c(); if (f_depth > 0) f_depth = f_depth - 1; emit_c(c); newline_c(); return; }
    if (c == 59) { emit_c(c); newline_c(); return; }
    if (c == 32 && f_head) return;
    if (c == 10) { newline_c(); return; }
    emit_c(c);
}

void feed_guarded(long c, long nxt) {
    if (!f_in_blk && !f_in_lc && !f_in_str && !f_in_chr) {
        if (c == 40) g_paren = g_paren + 1;
        else if (c == 41) { if (g_paren > 0) g_paren = g_paren - 1; }
        if (c == 59 && g_paren > 0) { emit_c(c); return; }
    }
    feed(c, nxt);
}

long match_prefix(char *s, char *p) {
    long i; i = 0;
    while (p[i]) { if (s[i] != p[i]) return 0; i = i + 1; }
    return 1;
}

int main(void) {
    struct kct_obj o; long argc; long fd; long tot; long k; long pos;
    long c; long nxt; long pk; long colon; long j; long files; long rbytes;
    long dlen; long nlen;

    argc = kct_argc();
    if (argc != 3) { err_s("usage: unpaste <paste.txt> <output-directory>\n"); return 2; }
    o.base = arg1; o.cap = 4096; if (kct_arg(1, &o) <= 0) return 2;
    o.base = arg2; o.cap = 4096; if (kct_arg(2, &o) <= 0) return 2;

    fd = sys_open(arg1, 0, 0);
    if (fd < 0) { err_s("cannot read paste file\n"); return 3; }
    tot = 0;
    while (tot < IN_CAP - 1) {
        k = sys_read(fd, in_buf + tot, (IN_CAP - 1) - tot);
        if (k <= 0) break;
        tot = tot + k;
    }
    sys_close(fd);

    f_fd = -1; reset_flow(); files = 0; rbytes = 0;
    pos = 0;
    while (pos < tot) {
        c = in_buf[pos] & 255;
        if (pos + 1 < tot) nxt = in_buf[pos + 1] & 255; else nxt = -1;

        if (c == 61) {
            pk = 0;
            while (pos + 1 + pk < tot && pk < 127 && (in_buf[pos + 1 + pk] & 255) != 61) {
                probe[pk] = in_buf[pos + 1 + pk];
                pk = pk + 1;
            }
            probe[pk] = 0;
            if (pos + 1 + pk < tot && (in_buf[pos + 1 + pk] & 255) == 61 && match_prefix(probe, " FILE ")) {
                colon = 0;
                while (colon < pk && probe[colon] != 58) colon = colon + 1;
                if (colon < pk) {
                    j = colon + 1;
                    while (j < pk && probe[j] == 32) j = j + 1;
                    nlen = 0;
                    while (j + nlen < pk && probe[j + nlen] != 32 && nlen < 127) {
                        name_buf[nlen] = probe[j + nlen]; nlen = nlen + 1;
                    }
                    name_buf[nlen] = 0;
                    if (f_fd >= 0) {
                        newline_c(); sys_close(f_fd);
                        out_s("  bytes "); out_u(rbytes); out_s(", breaks "); out_u(f_breaks); out_s("\n");
                    }
                    dlen = slen(arg2);
                    if (dlen + 1 + nlen >= 4096) { err_s("path too long\n"); return 3; }
                    j = 0; while (j < dlen) { out_path[j] = arg2[j]; j = j + 1; }
                    out_path[dlen] = 47;
                    j = 0; while (j <= nlen) { out_path[dlen + 1 + j] = name_buf[j]; j = j + 1; }
                    reset_flow(); rbytes = 0;
                    f_fd = sys_open(out_path, 193, 420);
                    if (f_fd < 0) { err_s("cannot write output file\n"); return 3; }
                    files = files + 1;
                    out_s("  FILE "); out_u(files); out_s(" -> "); out_s(out_path); out_s("\n");
                    pos = pos + 1 + pk + 1;
                    continue;
                }
            }
        }
        if (f_fd >= 0) { feed_guarded(c, nxt); rbytes = rbytes + 1; }
        pos = pos + 1;
    }
    if (f_fd >= 0) {
        newline_c(); sys_close(f_fd);
        out_s("  bytes "); out_u(rbytes); out_s(", breaks "); out_u(f_breaks); out_s("\n");
    }
    out_s("\nunpaste: wrote "); out_u(files); out_s(" file(s)\n");
    if (files == 0) return 1;
    return 0;
}
