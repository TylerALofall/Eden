/* kct_same_g.c - pure KCT byte-for-byte file comparer (replaces cmp as judge).
 * Usage: kct_same_g <a> <b>
 * Exit: 0 if identical, 1 if different (or unreadable) with first differing offset on stderr, 2 usage.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"

char pa[4096];
char pb[4096];
char ba[4096];
char bb[4096];
char nb[32];
char nr[32];

long slen(char *s) { long n; n = 0; while (s[n]) n++; return n; }
void say_err(char *s) {
    long n; long k; n = slen(s);
    while (n > 0) { k = sys_write(2, s, n); if (k <= 0) return; s += k; n -= k; }
}
void fmt_l(long v, char *d) {
    long i; long j;
    if (v == 0) { d[0] = 48; d[1] = 0; return; }
    i = 0; while (v > 0) { nr[i] = 48 + (v % 10); v = v / 10; i++; }
    j = 0; while (i > 0) { i--; d[j] = nr[i]; j++; } d[j] = 0;
}
int main(void) {
    struct kct_obj o;
    long fa; long fb; long off; long ka; long kb; long i;
    if (kct_argc() != 3) { say_err("usage: kct_same_g <a> <b>\n"); return 2; }
    o.base = pa; o.cap = 4096; if (kct_arg(1, &o) <= 0) return 2;
    o.base = pb; o.cap = 4096; if (kct_arg(2, &o) <= 0) return 2;
    fa = sys_open(pa, 0, 0); if (fa < 0) { say_err("ERR: cannot open a\n"); return 1; }
    fb = sys_open(pb, 0, 0); if (fb < 0) { sys_close(fa); say_err("ERR: cannot open b\n"); return 1; }
    off = 0;
    while (1) {
        ka = sys_read(fa, ba, 4096);
        kb = sys_read(fb, bb, 4096);
        if (ka < 0 || kb < 0) { sys_close(fa); sys_close(fb); say_err("ERR: read failed\n"); return 1; }
        i = 0;
        while (i < ka && i < kb) {
            if (ba[i] != bb[i]) {
                sys_close(fa); sys_close(fb);
                say_err("DIFF at offset "); fmt_l(off + i, nb); say_err(nb); say_err("\n");
                return 1;
            }
            i++;
        }
        if (ka != kb) {
            sys_close(fa); sys_close(fb);
            say_err("DIFF at EOF offset "); fmt_l(off + i, nb); say_err(nb); say_err("\n");
            return 1;
        }
        if (ka == 0) break;
        off += ka;
    }
    sys_close(fa); sys_close(fb);
    return 0;
}
