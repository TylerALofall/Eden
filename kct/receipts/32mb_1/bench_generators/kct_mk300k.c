/* kct_mk300k.c - Pure KCT C99 bench generator for 32MB Gate 1.
 *
 * Usage:
 *   1. kct_mk300k manifest <abs bench_dir> <num_dirs> <files_per_dir>
 *      Creates files <bench_dir>/dXXX/file_entry_XXXXXX_padding_for_32mb_manifest.txt
 *      (directories d000..dNNN pre-created) and writes MANIFEST.sha256 (> 32 MB for 300k files).
 *      Uses known SHA-256 of "kct\n" (computed once with kct_sha256) so all 300,000 files are valid.
 *   2. kct_mk300k big40 <abs out_file>
 *      Writes a deterministic 40,000,000-byte binary file in 64 KB chunks.
 *
 * Zero float, zero heap, zero standard headers, 100% frozen KCT chain.
 */

struct kct_obj {
    char *base;
    long cap;
};

long sys_open(char *path, long flags, long mode);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"

char mode[64];
char arg1[4096];
char arg2[64];
char arg3[64];
char fpath[8192];
char rel[512];
char mbuf[65536];
long mlen;
char dig[32];
char hex[65];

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

long app_pad(char *dst, long at, long cap, long v, long width)
{
    char tmp[32];
    long i;
    i = width - 1;
    while (i >= 0) {
        tmp[i] = 48 + (v % 10);
        v = v / 10;
        i--;
    }
    i = 0;
    while (i < width && at < cap - 1) {
        dst[at] = tmp[i];
        at++;
        i++;
    }
    dst[at] = 0;
    return at;
}

long flush_buf(long fd)
{
    long off;
    long w;
    if (mlen <= 0) return 0;
    off = 0;
    while (off < mlen) {
        w = sys_write(fd, mbuf + off, mlen - off);
        if (w <= 0) return -1;
        off += w;
    }
    mlen = 0;
    return 0;
}

long make_manifest_bench(long ndirs, long perdir)
{
    long d;
    long f;
    long id;
    long mfd;
    long fd;
    long at;
    long i;
    long v;
    char *alpha;
    char payload[4];

    payload[0] = 'k'; payload[1] = 'c'; payload[2] = 't'; payload[3] = 10;
    kct_sha256(payload, 4, dig);
    alpha = "0123456789abcdef";
    i = 0;
    while (i < 32) {
        v = dig[i] & 255;
        hex[2 * i] = alpha[v / 16];
        hex[2 * i + 1] = alpha[v % 16];
        i++;
    }
    hex[64] = 0;

    at = 0;
    at = app(fpath, at, 8192, arg1);
    at = app(fpath, at, 8192, "/MANIFEST.sha256");
    mfd = sys_open(fpath, 577, 420);
    if (mfd < 0) return 1;

    mlen = 0;
    id = 0;
    d = 0;
    while (d < ndirs) {
        f = 0;
        while (f < perdir) {
            at = 0;
            at = app(rel, at, 512, "d");
            at = app_pad(rel, at, 512, d, 3);
            at = app(rel, at, 512, "/file_entry_");
            at = app_pad(rel, at, 512, id, 6);
            at = app(rel, at, 512, "_padding_for_32mb_manifest.txt");

            at = 0;
            at = app(fpath, at, 8192, arg1);
            at = app(fpath, at, 8192, "/");
            app(fpath, at, 8192, rel);
            fd = sys_open(fpath, 577, 420);
            if (fd < 0) { sys_close(mfd); return 1; }
            if (sys_write(fd, payload, 4) != 4) { sys_close(fd); sys_close(mfd); return 1; }
            sys_close(fd);

            mlen = app(mbuf, mlen, 65536, hex);
            mlen = app(mbuf, mlen, 65536, "  ");
            mlen = app(mbuf, mlen, 65536, rel);
            mlen = app(mbuf, mlen, 65536, "\n");
            if (mlen > 60000) {
                if (flush_buf(mfd) < 0) { sys_close(mfd); return 1; }
            }
            id++;
            f++;
        }
        d++;
    }
    if (flush_buf(mfd) < 0) { sys_close(mfd); return 1; }
    sys_close(mfd);
    return 0;
}

long make_big40(void)
{
    long fd;
    long rem;
    long chunk;
    long i;
    long off;
    long w;
    long st;
    fd = sys_open(arg1, 577, 420);
    if (fd < 0) return 1;
    st = 1234567;
    rem = 40000000;
    while (rem > 0) {
        chunk = 65536;
        if (rem < chunk) chunk = rem;
        i = 0;
        while (i < chunk) {
            st = (st * 1103515245 + 12345) & 2147483647;
            mbuf[i] = (st / 65536) & 255;
            i++;
        }
        off = 0;
        while (off < chunk) {
            w = sys_write(fd, mbuf + off, chunk - off);
            if (w <= 0) { sys_close(fd); return 1; }
            off += w;
        }
        rem -= chunk;
    }
    sys_close(fd);
    return 0;
}

long main(void)
{
    struct kct_obj o;
    long ac;
    ac = kct_argc();
    if (ac < 3) return 2;
    o.base = mode; o.cap = 64; if (kct_arg(1, &o) <= 0) return 2;
    o.base = arg1; o.cap = 4096; if (kct_arg(2, &o) <= 0 || arg1[0] != 47) return 2;
    if (seq(mode, "manifest") && ac == 5) {
        o.base = arg2; o.cap = 64; kct_arg(3, &o);
        o.base = arg3; o.cap = 64; kct_arg(4, &o);
        return make_manifest_bench(pnum(arg2), pnum(arg3));
    }
    if (seq(mode, "big40") && ac == 3) {
        return make_big40();
    }
    return 2;
}
