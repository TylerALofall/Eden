/* kct_inv_fixture.c - Wave 2 job 07A: writes the planted fixtures (Duet, 2026-12-03). No host tool writes a fixture.
 * Usage:
 *   kct_inv_fixture text <new file> <line>             a new file holding <line> and one LF (refused if it exists)
 *   kct_inv_fixture add <existing file> <line>         appends <line> and one LF (refused if the file is missing)
 *   kct_inv_fixture flip <source> <new file> <offset>  a new file = <source> with the byte at <offset> XOR 1
 * Exit 0 written, 1 refused (reason on standard error), 2 usage. Never writes over a file. Paths absolute. */

struct kct_obj {
    char *base;
    long cap;
};

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);
long sys_open(char *path, long flags, long mode);
long sys_close(long fd);

#include "kct_argc.c"
#include "kct_arg.c"

char cmd[64];
char p1[4096];
char p2[4096];
char ln[4096];
char fb[1048576];

long slen(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    return n;
}

long seq(char *a, char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

long getarg(long i, char *buf, long cap)
{
    struct kct_obj o;
    o.base = buf;
    o.cap = cap;
    return kct_arg(i, &o);
}

long no(char *r)
{
    sys_write(2, "kct_inv_fixture: refused: ", 26);
    sys_write(2, r, slen(r));
    sys_write(2, "\n", 1);
    return 1;
}

long wall(long fd, char *b, long n)
{
    long k;
    long w;
    k = 0;
    while (k < n) {
        w = sys_write(fd, b + k, n - k);
        if (w <= 0) return -1;
        k = k + w;
    }
    return 0;
}

long num(char *s)
{
    long v;
    long k;
    v = 0;
    k = 0;
    if (s[0] == 0) return -1;
    while (s[k]) {
        if (s[k] < 48 || s[k] > 57 || k >= 12) return -1;
        v = v * 10 + s[k] - 48;
        k++;
    }
    return v;
}

int main(void)
{
    long fd;
    long n;
    long r;
    long off;
    char one[4];
    if (kct_argc() < 4 || getarg(1, cmd, 64) <= 0) return 2;
    if (seq(cmd, "text") || seq(cmd, "add")) {
        if (kct_argc() != 4 || getarg(2, p1, 4096) <= 0 || p1[0] != 47 || getarg(3, ln, 4090) < 0) return 2;
        n = slen(ln);
        ln[n] = 10;
        if (seq(cmd, "text")) fd = sys_open(p1, 193, 420);
        else {
            fd = sys_open(p1, 0, 0);
            if (fd < 0) return no("the file to add to is missing");
            sys_close(fd);
            fd = sys_open(p1, 1089, 420);
        }
        if (fd < 0) return no("cannot make the file (it may exist)");
        r = wall(fd, ln, n + 1);
        sys_close(fd);
        if (r < 0) return no("write failed");
        return 0;
    }
    if (seq(cmd, "flip")) {
        if (kct_argc() != 5 || getarg(2, p1, 4096) <= 0 || getarg(3, p2, 4096) <= 0 || getarg(4, ln, 64) <= 0) return 2;
        if (p1[0] != 47 || p2[0] != 47) return 2;
        off = num(ln);
        if (off < 0) return 2;
        fd = sys_open(p1, 0, 0);
        if (fd < 0) return no("the source is missing");
        n = 0;
        while (n < 1048576) {
            r = sys_read(fd, fb + n, 1048576 - n);
            if (r <= 0) break;
            n = n + r;
        }
        if (n >= 1048576) {
            r = sys_read(fd, one, 1);
            sys_close(fd);
            return no("the source is 1,048,576 bytes or more");
        }
        sys_close(fd);
        if (off >= n) return no("the offset is past the end of the source");
        if (fb[off] & 1) fb[off] = fb[off] - 1; else fb[off] = fb[off] + 1;
        fd = sys_open(p2, 193, 420);
        if (fd < 0) return no("cannot make the new file (it may exist)");
        r = wall(fd, fb, n);
        sys_close(fd);
        if (r < 0) return no("write failed");
        return 0;
    }
    return 2;
}
