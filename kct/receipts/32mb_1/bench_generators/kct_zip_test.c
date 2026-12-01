/* kct_zip_test.c - Pure KCT C99 test harness for Phase 2 (Gate 2).
 *
 * Modes:
 *   1. kct_zip_test check <abs zip>
 *      Pass 1 (kzs_open) + Pass 2 (walk every entry in offset order, verify local header,
 *      inflate/CRC/ddesc). Prints "OK entries=<N> bytes=<B>\n" and exits 0, or exits 1 on refusal.
 *   2. kct_zip_test extract <abs zip> <entry_idx> <abs out_file>
 *      Extracts entry <entry_idx> to <out_file> via streaming kzs_walk_read_fd (handles 40 MB+).
 *   3. kct_zip_test old4 <abs zip>
 *      Runs old 4 calls (kz_load, kz_count, kz_name, kz_get) and compares every entry
 *      byte-for-byte against kzs_open + kzs_walk_read_mem. Exits 0 if 100% identical.
 *
 * Zero float, zero heap, zero standard headers, 100% frozen KCT chain.
 */

struct kct_obj {
    char *base;
    long cap;
};

long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_zip.h"
#include "kct_zip.c"

char mode[64];
char zpath[4096];
char arg3[4096];
char arg4[4096];
char outln[512];
char zmem[1048576];
char ebuf1[1048576];
char ebuf2[1048576];
char nm1[4096];
char nm2[4096];

long seq(char *a, char *b)
{
    long i;
    i = 0;
    while (a[i] && b[i] && a[i] == b[i]) i++;
    return a[i] == 0 && b[i] == 0;
}

long pnum(char *s)
{
    long i;
    long v;
    i = 0; v = 0;
    while (s[i] >= 48 && s[i] <= 57) { v = v * 10 + (s[i] - 48); i++; }
    return v;
}

long app(char *dst, long at, long cap, char *s)
{
    long i;
    i = 0;
    while (s[i] && at < cap - 1) { dst[at] = s[i]; at++; i++; }
    dst[at] = 0;
    return at;
}

long appn(char *dst, long at, long cap, long v)
{
    char tmp[32];
    long n;
    if (v == 0) { if (at < cap - 1) { dst[at] = 48; at++; } dst[at] = 0; return at; }
    n = 0;
    while (v > 0 && n < 30) { tmp[n] = 48 + (v % 10); v = v / 10; n++; }
    while (n > 0 && at < cap - 1) { n--; dst[at] = tmp[n]; at++; }
    dst[at] = 0;
    return at;
}

void say(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    sys_write(1, s, n);
}

long main(void)
{
    struct kct_obj o;
    long ac;
    long nent;
    long i;
    long idx;
    long n;
    long tot;
    long fd;
    long at;
    long zlen;
    long ocnt;
    long n1;
    long n2;
    long k;

    ac = kct_argc();
    if (ac < 3) return 2;
    o.base = mode; o.cap = 64; if (kct_arg(1, &o) <= 0) return 2;
    o.base = zpath; o.cap = 4096; if (kct_arg(2, &o) <= 0 || zpath[0] != 47) return 2;

    if (seq(mode, "check") && ac == 3) {
        nent = kzs_open(zpath);
        if (nent < 0) return 1;
        if (kzs_walk_begin(zpath) < 0) return 1;
        tot = 0;
        i = 0;
        while (i < nent) {
            idx = kzs_walk_order(i);
            n = kzs_walk_read_null(idx);
            if (n < 0) { kzs_walk_end(); return 1; }
            tot += n;
            i++;
        }
        kzs_walk_end();
        at = 0;
        at = app(outln, at, 512, "OK entries=");
        at = appn(outln, at, 512, nent);
        at = app(outln, at, 512, " bytes=");
        at = appn(outln, at, 512, tot);
        at = app(outln, at, 512, "\n");
        say(outln);
        return 0;
    }

    if (seq(mode, "extract") && ac == 5) {
        o.base = arg3; o.cap = 4096; kct_arg(3, &o);
        o.base = arg4; o.cap = 4096; kct_arg(4, &o);
        idx = pnum(arg3);
        nent = kzs_open(zpath);
        if (nent < 0 || idx < 0 || idx >= nent) return 1;
        fd = sys_open(arg4, 577, 420);
        if (fd < 0) return 1;
        if (kzs_walk_begin(zpath) < 0) { sys_close(fd); return 1; }
        n = kzs_walk_read_fd(idx, fd);
        kzs_walk_end();
        sys_close(fd);
        if (n < 0) return 1;
        return 0;
    }

    if (seq(mode, "old4") && ac == 3) {
        zlen = kz_load(zpath, zmem, 1048576);
        if (zlen < 0) return 1;
        ocnt = kz_count(zmem, zlen);
        nent = kzs_open(zpath);
        if (ocnt < 0 || nent != ocnt) return 1;
        if (kzs_walk_begin(zpath) < 0) return 1;
        i = 0;
        while (i < nent) {
            idx = kzs_walk_order(i);
            n1 = kz_name(zmem, zlen, idx, nm1, 4096);
            n2 = kzs_name(idx, nm2, 4096);
            if (n1 < 0 || n1 != n2 || !seq(nm1, nm2)) { kzs_walk_end(); return 1; }
            n1 = kz_get(zmem, zlen, idx, ebuf1, 1048576);
            n2 = kzs_walk_read_mem(idx, ebuf2, 1048576);
            if (n1 < 0 || n1 != n2) { kzs_walk_end(); return 1; }
            k = 0;
            while (k < n1) {
                if (ebuf1[k] != ebuf2[k]) { kzs_walk_end(); return 1; }
                k++;
            }
            i++;
        }
        kzs_walk_end();
        return 0;
    }

    return 2;
}
