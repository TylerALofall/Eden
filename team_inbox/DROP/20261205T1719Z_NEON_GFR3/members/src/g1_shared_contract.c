/* g1_shared_contract.c - Stage 3 Canonical G1 Shared Contract (WO01-03).
 * Pure 5-syscall KCT C99; zero heap, zero float, zero libc, zero STONE edits.
 * Joined onto each of the 4 G1 module bodies via authorized kct_tu_join.
 */
struct kct_obj { char *base; long cap; };
long sys_open(char *path, long flags, long mode);
long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);
#include "kct_argc.c"
#include "kct_arg.c"
#include "kct_sha256.c"

#define PATH_CAP 1024
#define CTX_CAP 16384
#define FILE_CAP 65536
#define ARENA_PYR64K 65536
#define ARENA_LEG16K 16384
#define SLOTS_PYR64K 16
#define SLOTS_LEG16K 8
#define RESERVE_BYTES 8192
#define BASE_DESC_FLOOR 2
#define COMPACT_CAP 607
#define CHAIN_CAP 65536
#define MAX_TX 64
#define MAX_EVICT 64

char g_num_buf[32];
char g_sha_raw[32];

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

long str_starts(char *s, char *pre)
{
    long i;
    i = 0;
    while (pre[i]) {
        if (s[i] != pre[i]) return 0;
        i = i + 1;
    }
    return 1;
}

void scopy(char *dst, char *src, long cap)
{
    long i;
    i = 0;
    while (src[i] && i + 1 < cap) {
        dst[i] = src[i];
        i = i + 1;
    }
    dst[i] = 0;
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
    char tmp[32];
    long i;
    long j;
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
        g_num_buf[j] = tmp[i];
        j = j + 1;
    }
    g_num_buf[j] = 0;
    return ws(g_num_buf);
}

void fmt_dec(long v, char *out)
{
    char tmp[32];
    long i;
    long j;
    if (v == 0) { out[0] = 48; out[1] = 0; return; }
    i = 0;
    while (v > 0) {
        tmp[i] = 48 + (v % 10);
        v = v / 10;
        i = i + 1;
    }
    j = 0;
    while (i > 0) {
        i = i - 1;
        out[j] = tmp[i];
        j = j + 1;
    }
    out[j] = 0;
}

void fmt_cid8(long id, char *out)
{
    long i;
    i = 7;
    while (i >= 0) {
        out[i] = 48 + (id % 10);
        id = id / 10;
        i = i - 1;
    }
    out[8] = 0;
}

void sha256_hex(char *data, long len, char *hex)
{
    char *hd;
    long i;
    long b;
    kct_sha256(data, len, g_sha_raw);
    hd = "0123456789abcdef";
    i = 0;
    while (i < 32) {
        b = g_sha_raw[i] & 255;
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

/* Strict canonical non-negative 63-bit integer parser.
 * Rejects empty, leading zero ("01"), non-digits ("1abc"), and >= 2^63.
 * Returns: 0 on OK (*out set), -1 on BAD_NUMERIC, -2 on NUMERIC_OVERFLOW.
 */
long parse_u63_strict(char *s, long *out)
{
    long i;
    long v;
    long d;
    long lim;
    if (s[0] == 0) return -1;
    if (s[0] == 48 && s[1] != 0) return -1;
    lim = 922337203685477580; /* INT64_MAX / 10 */
    v = 0;
    i = 0;
    while (s[i]) {
        if (s[i] < 48 || s[i] > 57) return -1;
        d = s[i] - 48;
        if (v > lim) return -2;
        if (v == lim && d > 7) return -2;
        v = v * 10 + d;
        i = i + 1;
    }
    *out = v;
    return 0;
}

long valid_name(char *s)
{
    long i;
    long c;
    if (s[0] == 0) return 0;
    i = 0;
    while (s[i]) {
        if (i >= 31) return 0;
        c = s[i] & 255;
        if (!((c >= 48 && c <= 57) || (c >= 65 && c <= 90) || (c >= 97 && c <= 122) || c == 95 || c == 45)) return 0;
        i = i + 1;
    }
    return 1;
}

long valid_text_bytes(char *buf, long len)
{
    long i;
    long c;
    i = 0;
    while (i < len) {
        c = buf[i] & 255;
        if (c != 10 && (c < 32 || c > 126)) return 0;
        i = i + 1;
    }
    return 1;
}

long join_path_checked(char *dir, char *name, char *out)
{
    long dl;
    long nl;
    long i;
    dl = slen(dir);
    nl = slen(name);
    if (dl + 1 + nl + 1 > PATH_CAP) return 0;
    i = 0;
    while (i < dl) { out[i] = dir[i]; i = i + 1; }
    out[dl] = 47;
    i = 0;
    while (i < nl) { out[dl + 1 + i] = name[i]; i = i + 1; }
    out[dl + 1 + nl] = 0;
    return 1;
}

/* Checked file read distinguishing ENOENT (-2), other open/read error (-3),
 * and OVER_CAPACITY (-4). Returns >= 0 byte count on success.
 */
long read_file_checked(char *path, char *buf, long cap)
{
    long fd;
    long tot;
    long k;
    char probe;
    fd = sys_open(path, 0, 0);
    if (fd == -2) return -2;
    if (fd < 0) return -3;
    tot = 0;
    while (1) {
        if (tot < cap) {
            k = sys_read(fd, buf + tot, cap - tot);
            if (k < 0) { sys_close(fd); return -3; }
            if (k == 0) break;
            tot = tot + k;
        } else {
            k = sys_read(fd, &probe, 1);
            if (k < 0) { sys_close(fd); return -3; }
            if (k == 0) break;
            sys_close(fd);
            return -4;
        }
    }
    if (sys_close(fd) != 0) return -3;
    return tot;
}

/* Write file with O_WRONLY|O_CREAT|O_TRUNC (577) or O_EXCL (193) + checked close */
long write_file_checked(char *path, char *buf, long len, long excl)
{
    long fd;
    long flags;
    if (excl) flags = 193;
    else flags = 577;
    fd = sys_open(path, flags, 420);
    if (fd < 0) return 0;
    if (!write_all(fd, buf, len)) { sys_close(fd); return 0; }
    if (sys_close(fd) != 0) return 0;
    return 1;
}

/* Established 13 A5 self-reflection prompts (SHAKTI_RESPONSE_DESIGN_1.txt Addendum 1) */
char *a5_prompt(long idx)
{
    if (idx == 1) return "Title the last 10 tool calls";
    if (idx == 2) return "Summary";
    if (idx == 3) return "Did I finish - if no, the reason";
    if (idx == 4) return "Was it successful";
    if (idx == 5) return "If I was to redo it, what would I do different";
    if (idx == 6) return "Tools used";
    if (idx == 7) return "What tools would have helped";
    if (idx == 8) return "What could Tyler have done different to help";
    if (idx == 9) return "What files did I save, and their paths";
    if (idx == 10) return "Memories recalled that helped, by the epoch of the first memory in the batch";
    if (idx == 11) return "Notes";
    if (idx == 12) return "Meta tags for auto-search - shoot for 15";
    return "Cross reference - override all additional memory sets to link this to:";
}
