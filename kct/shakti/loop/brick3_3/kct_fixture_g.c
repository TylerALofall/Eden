/* kct_fixture_g.c - pure KCT fixture writer (no host tools write any fixture).
 * Usage:
 *   kct_fixture_g logbytes <out> <target_bytes>   (even >= 2: writes "a b\n" + trailing "x\n" / "xx\n" to exact target_bytes)
 *   kct_fixture_g fill <out> <byte_val> <count>   (writes byte_val count times, flags 193)
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"

char cmd[32];
char outp[4096];
char a2[64];
char a3[64];
char buf[4096];

long streq(char *a, char *b) { long i; i = 0; while (a[i] && a[i] == b[i]) i++; return a[i] == b[i]; }
long parse_l(char *s) {
    long i; long v;
    if (s[0] == 0) return -1;
    v = 0; i = 0;
    while (s[i]) {
        if (s[i] < 48 || s[i] > 57) return -1;
        v = v * 10 + (s[i] - 48);
        i++;
    }
    return v;
}
void write_all(long fd, char *p, long n) {
    long k;
    while (n > 0) {
        k = sys_write(fd, p, n);
        if (k <= 0) return;
        p += k; n -= k;
    }
}
int main(void) {
    long argc; long fd; long bv; long cnt; long i; long rem; long q;
    struct kct_obj o;
    argc = kct_argc();
    if (argc < 4) return 2;
    o.base = cmd; o.cap = 32; if (kct_arg(1, &o) <= 0) return 2;
    o.base = outp; o.cap = 4096; if (kct_arg(2, &o) <= 0) return 2;

    if (streq(cmd, "logbytes")) {
        if (argc != 4) return 2;
        o.base = a2; o.cap = 64; if (kct_arg(3, &o) <= 0) return 2;
        cnt = parse_l(a2);
        if (cnt < 0 || cnt == 1) return 2;
        fd = sys_open(outp, 193, 420);
        if (fd < 0) return 1;
        if (cnt == 0) { sys_close(fd); return 0; }
        /* Fill with 4-byte "a b\n" lines leaving rem in {0, 2, 3} (avoid rem==1) */
        q = cnt / 4;
        rem = cnt % 4;
        if (rem == 1) { q = q - 1; rem = 5; }
        i = 0;
        while (i < 1024) {
            buf[i * 4 + 0] = 97; buf[i * 4 + 1] = 32; buf[i * 4 + 2] = 98; buf[i * 4 + 3] = 10;
            i++;
        }
        while (q >= 1024) { write_all(fd, buf, 4096); q = q - 1024; }
        if (q > 0) write_all(fd, buf, q * 4);
        if (rem > 0) {
            i = 0;
            while (i < rem - 1) { buf[i] = 120; i++; }
            buf[rem - 1] = 10;
            write_all(fd, buf, rem);
        }
        sys_close(fd);
        return 0;
    }
    if (streq(cmd, "fill")) {
        if (argc != 5) return 2;
        o.base = a2; o.cap = 64; if (kct_arg(3, &o) <= 0) return 2;
        o.base = a3; o.cap = 64; if (kct_arg(4, &o) <= 0) return 2;
        bv = parse_l(a2); cnt = parse_l(a3);
        if (bv < 0 || bv > 255 || cnt < 0) return 2;
        fd = sys_open(outp, 193, 420);
        if (fd < 0) return 1;
        i = 0; while (i < 4096) { buf[i] = bv; i++; }
        while (cnt >= 4096) { write_all(fd, buf, 4096); cnt = cnt - 4096; }
        if (cnt > 0) write_all(fd, buf, cnt);
        sys_close(fd);
        return 0;
    }
    return 2;
}
