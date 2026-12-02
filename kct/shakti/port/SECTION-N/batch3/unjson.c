/* unjson.c - KCT port of SECTION-N/unjson.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 5 (stdio.h/stdlib.h/string.h, FILE*, strtol, ungetc).
 * Ported to KCT C99: buffered sys_read/sys_write, zero standard headers, zero heap.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"

#define IO_CAP 4096
char arg1[4096];
char arg2[64];
char rbuf[IO_CAP];
char obuf[IO_CAP];
long rpos;
long rlen;
long rfd;
long opos;
long g_has_push;
long g_push_c;
char num_r[32];
char num_b[32];

long slen(char *s) { long n; n = 0; while (s[n]) n = n + 1; return n; }
void wall(long fd, char *p, long n) { long k; while (n > 0) { k = sys_write(fd, p, n); if (k <= 0) return; p = p + k; n = n - k; } }
void err_s(char *s) { wall(2, s, slen(s)); }
void err_u(long v) {
    long i; long j;
    if (v == 0) { err_s("0"); return; }
    i = 0; while (v > 0) { num_r[i] = 48 + (v % 10); v = v / 10; i = i + 1; }
    j = 0; while (i > 0) { i = i - 1; num_b[j] = num_r[i]; j = j + 1; }
    num_b[j] = 0; err_s(num_b);
}
void flush_out(void) { if (opos > 0) { wall(1, obuf, opos); opos = 0; } }
void put_b(long c) {
    if (opos >= IO_CAP) flush_out();
    obuf[opos] = c; opos = opos + 1;
}
long next_b(void) {
    long c;
    if (g_has_push) { g_has_push = 0; return g_push_c; }
    if (rpos >= rlen) {
        rlen = sys_read(rfd, rbuf, IO_CAP);
        rpos = 0;
        if (rlen <= 0) return -1;
    }
    c = rbuf[rpos] & 255;
    rpos = rpos + 1;
    return c;
}
long hexval(long c) {
    if (c >= 48 && c <= 57) return c - 48;
    if (c >= 97 && c <= 102) return c - 87;
    if (c >= 65 && c <= 70) return c - 55;
    return -1;
}
long put_utf8(unsigned long cp) {
    if (cp < 128) { put_b(cp); return 1; }
    if (cp < 2048) { put_b(192 | (cp >> 6)); put_b(128 | (cp & 63)); return 1; }
    if (cp < 65536) { put_b(224 | (cp >> 12)); put_b(128 | ((cp >> 6) & 63)); put_b(128 | (cp & 63)); return 1; }
    if (cp <= 1114111) {
        put_b(240 | (cp >> 18)); put_b(128 | ((cp >> 12) & 63));
        put_b(128 | ((cp >> 6) & 63)); put_b(128 | (cp & 63)); return 1;
    }
    return 0;
}
long read_u4(void) {
    long v; long k; long c; long h;
    v = 0; k = 0;
    while (k < 4) {
        c = next_b(); if (c < 0) return -1;
        h = hexval(c); if (h < 0) return -1;
        v = (v << 4) | h;
        k = k + 1;
    }
    return v;
}
long parse_pos(char *s) {
    long i; long v;
    if (s[0] == 0) return -1;
    v = 0; i = 0;
    while (s[i]) { if (s[i] < 48 || s[i] > 57) return -1; v = v * 10 + (s[i] - 48); i = i + 1; }
    return v;
}

int main(void) {
    struct kct_obj o; long argc; long want; long line; long c;
    long escapes; long newlines; long unicode; long bad;
    long hi; long a; long b; long lo; unsigned long cp;

    argc = kct_argc();
    if (argc != 3) { err_s("usage: unjson <file.jsonl> <line-number>\n"); return 2; }
    o.base = arg1; o.cap = 4096; if (kct_arg(1, &o) <= 0) return 2;
    o.base = arg2; o.cap = 64; if (kct_arg(2, &o) <= 0) return 2;
    want = parse_pos(arg2);
    if (want < 1) { err_s("line number must be 1 or more\n"); return 2; }

    rfd = sys_open(arg1, 0, 0);
    if (rfd < 0) { err_s("cannot read input file\n"); return 3; }
    rpos = 0; rlen = 0; opos = 0; g_has_push = 0;
    line = 1; escapes = 0; newlines = 0; unicode = 0; bad = 0;

    while (line < want) {
        c = next_b();
        if (c < 0) { sys_close(rfd); err_s("file has fewer lines\n"); return 3; }
        if (c == 10) line = line + 1;
    }

    while (1) {
        c = next_b();
        if (c < 0 || c == 10) break;
        if (c != 92) { put_b(c); continue; }
        c = next_b();
        if (c < 0) { put_b(92); break; }
        escapes = escapes + 1;
        if (c == 110) { put_b(10); newlines = newlines + 1; }
        else if (c == 116) put_b(9);
        else if (c == 114) put_b(13);
        else if (c == 98) put_b(8);
        else if (c == 102) put_b(12);
        else if (c == 34) put_b(34);
        else if (c == 47) put_b(47);
        else if (c == 92) put_b(92);
        else if (c == 117) {
            hi = read_u4();
            if (hi < 0) { bad = bad + 1; put_b(92); put_b(117); }
            else if (hi >= 55296 && hi <= 56319) {
                a = next_b(); b = next_b();
                if (a == 92 && b == 117) {
                    lo = read_u4();
                    if (lo >= 56320 && lo <= 57343) {
                        cp = 65536 + (((hi - 55296) << 10) | (lo - 56320));
                        if (!put_utf8(cp)) bad = bad + 1;
                        unicode = unicode + 1;
                    } else bad = bad + 1;
                } else {
                    if (a >= 0) { g_has_push = 1; g_push_c = a; }
                    bad = bad + 1;
                }
            } else {
                if (!put_utf8(hi)) bad = bad + 1;
                unicode = unicode + 1;
            }
        } else {
            put_b(92); put_b(c); escapes = escapes - 1;
        }
    }
    flush_out();
    sys_close(rfd);

    err_s("unjson: line "); err_u(want);
    err_s("  escapes "); err_u(escapes);
    err_s(" (newlines "); err_u(newlines);
    err_s(", u "); err_u(unicode);
    err_s(")  undecodable "); err_u(bad); err_s("\n");
    if (bad != 0) return 1;
    return 0;
}
