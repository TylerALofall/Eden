/* kct_tu_join.c - Bounded pure-KCT translation-unit assembler (A19-02, C26-03).
 * Cap: 131072 bytes. Exclusive fresh output (O_WRONLY|O_CREAT|O_EXCL).
 * Enforces non-empty LF-terminated inputs (MISSING_TRAILING_LF), alias
 * exclusion, checked open/read/write/close, and full input+output SHA-256.
 * Pure 5-syscall KCT C99; zero libc, zero heap, zero STONE modifications.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"

#define TU_CAP 131072
#define PATH_CAP 1024
#define MAX_INPUTS 16

char out_path[PATH_CAP];
char in_paths[16384]; /* MAX_INPUTS * PATH_CAP */
char out_buf[TU_CAP];
char ver_buf[TU_CAP];
char in_sha_raw[32];
char out_sha_raw[32];
char in_sha_hex[65];
char out_sha_hex[65];
char num_buf[32];

long get_arg(long idx, char *buf, long cap)
{
    struct kct_obj o;
    o.base = buf;
    o.cap = cap;
    return kct_arg(idx, &o);
}

long slen(char *s)
{
    long n;
    n = 0;
    while (s[n]) n = n + 1;
    return n;
}

long streq(char *a, char *b)
{
    long i;
    i = 0;
    while (a[i] && a[i] == b[i]) i = i + 1;
    return a[i] == b[i];
}

long write_all(long fd, char *p, long n)
{
    long k;
    while (n > 0) {
        k = sys_write(fd, p, n);
        if (k <= 0) return 0;
        p = p + k;
        n = n - k;
    }
    return 1;
}

long ws(char *s)
{
    return write_all(1, s, slen(s));
}

long wdec(long v)
{
    long i;
    long j;
    char tmp[32];
    if (v == 0) return ws("0");
    if (v < 0) { ws("-"); v = 0 - v; }
    i = 0;
    while (v > 0) {
        tmp[i] = 48 + (v % 10);
        v = v / 10;
        i = i + 1;
    }
    j = 0;
    while (i > 0) {
        i = i - 1;
        num_buf[j] = tmp[i];
        j = j + 1;
    }
    num_buf[j] = 0;
    return ws(num_buf);
}

void to_hex32(char *raw, char *hex)
{
    char *hd;
    long i;
    long b;
    hd = "0123456789abcdef";
    i = 0;
    while (i < 32) {
        b = raw[i] & 255;
        hex[i * 2] = hd[(b >> 4) & 15];
        hex[i * 2 + 1] = hd[b & 15];
        i = i + 1;
    }
    hex[64] = 0;
}

long refuse(char *reason, long code)
{
    ws("REFUSED reason=");
    ws(reason);
    ws("\n");
    return code;
}

long main(void)
{
    long ac;
    long nin;
    long i;
    long r;
    long fd;
    long k;
    long tot;
    long fbytes;
    long vtot;
    char probe;
    char *ip;

    ac = kct_argc();
    if (ac < 3) return refuse("BAD_ARGC", 2);
    nin = ac - 2;
    if (nin > MAX_INPUTS) return refuse("TOO_MANY_INPUTS", 2);

    r = get_arg(1, out_path, PATH_CAP);
    if (r < 0 || r >= PATH_CAP) return refuse("ARG_OVERFLOW", 2);

    i = 0;
    while (i < nin) {
        ip = in_paths + (i * PATH_CAP);
        r = get_arg(i + 2, ip, PATH_CAP);
        if (r < 0 || r >= PATH_CAP) return refuse("ARG_OVERFLOW", 2);
        if (streq(out_path, ip)) return refuse("OUT_ALIAS_INPUT", 1);
        i = i + 1;
    }

    /* Pass 1: Read all inputs into bounded buffer BEFORE opening output.
     * Enforce non-empty LF-terminated boundary on every input (C26-03).
     */
    tot = 0;
    i = 0;
    while (i < nin) {
        ip = in_paths + (i * PATH_CAP);
        fd = sys_open(ip, 0, 0);
        if (fd < 0) return refuse("INPUT_OPEN_FAIL", 1);
        fbytes = 0;
        while (1) {
            if (tot < TU_CAP) {
                k = sys_read(fd, out_buf + tot, TU_CAP - tot);
                if (k < 0) { sys_close(fd); return refuse("INPUT_READ_FAIL", 1); }
                if (k == 0) break;
                tot = tot + k;
                fbytes = fbytes + k;
            } else {
                k = sys_read(fd, &probe, 1);
                if (k < 0) { sys_close(fd); return refuse("INPUT_READ_FAIL", 1); }
                if (k == 0) break;
                sys_close(fd);
                return refuse("OVER_CAPACITY", 1);
            }
        }
        if (sys_close(fd) != 0) return refuse("INPUT_CLOSE_FAIL", 1);
        if (fbytes == 0 || out_buf[tot - 1] != 10) return refuse("MISSING_TRAILING_LF", 1);
        i = i + 1;
    }

    kct_sha256(out_buf, tot, in_sha_raw);
    to_hex32(in_sha_raw, in_sha_hex);

    /* Pass 2: Exclusive fresh output write (O_WRONLY|O_CREAT|O_EXCL = 193, mode 0644 = 420) */
    fd = sys_open(out_path, 193, 420);
    if (fd < 0) return refuse("OUT_EXISTS_OR_OPEN_FAIL", 1);
    if (!write_all(fd, out_buf, tot)) {
        sys_close(fd);
        return refuse("OUTPUT_WRITE_FAIL", 1);
    }
    if (sys_close(fd) != 0) return refuse("OUTPUT_CLOSE_FAIL", 1);

    /* Pass 3: Read back entire output and verify exact bytes + SHA-256 */
    fd = sys_open(out_path, 0, 0);
    if (fd < 0) return refuse("VERIFY_OPEN_FAIL", 1);
    vtot = 0;
    while (1) {
        if (vtot < TU_CAP) {
            k = sys_read(fd, ver_buf + vtot, TU_CAP - vtot);
            if (k < 0) { sys_close(fd); return refuse("VERIFY_READ_FAIL", 1); }
            if (k == 0) break;
            vtot = vtot + k;
        } else {
            k = sys_read(fd, &probe, 1);
            if (k < 0) { sys_close(fd); return refuse("VERIFY_READ_FAIL", 1); }
            if (k == 0) break;
            sys_close(fd);
            return refuse("VERIFY_SIZE_MISMATCH", 1);
        }
    }
    if (sys_close(fd) != 0) return refuse("VERIFY_CLOSE_FAIL", 1);
    if (vtot != tot) return refuse("VERIFY_SIZE_MISMATCH", 1);

    i = 0;
    while (i < tot) {
        if (out_buf[i] != ver_buf[i]) return refuse("VERIFY_BYTE_MISMATCH", 1);
        i = i + 1;
    }

    kct_sha256(ver_buf, vtot, out_sha_raw);
    to_hex32(out_sha_raw, out_sha_hex);
    if (!streq(in_sha_hex, out_sha_hex)) return refuse("VERIFY_SHA_MISMATCH", 1);

    ws("TU_JOIN_OK inputs=");
    wdec(nin);
    ws(" bytes=");
    wdec(tot);
    ws(" sha256=");
    ws(out_sha_hex);
    ws("\n");
    return 0;
}
