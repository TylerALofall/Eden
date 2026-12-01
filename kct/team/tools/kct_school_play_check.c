/* kct_school_play_check.c - Pure KCT C99 untaught-character checker for PLAYLIST.txt.
 *
 * Usage: kct_school_play_check <abs lib root> <abs play out dir>
 * Walks PLAYLIST.txt; verifies every char @addr drawn by any .word or .card
 * frame is an item that appeared at or before that frame.
 * Exit codes: 0 pass, 1 violation/error, 2 usage.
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

char lib_root[4096];
char play_dir[4096];
char pathbuf[8192];
char playbuf[1048576];
char recipe[65536];

char seen_addrs[262144];
long seen_off[4096];
long n_seen;
long seen_used;

long slen(char *s)
{
    long i;
    i = 0;
    while (s[i]) i++;
    return i;
}

long seq(char *a, char *b)
{
    long i;
    i = 0;
    while (a[i] && b[i] && a[i] == b[i]) i++;
    return a[i] == 0 && b[i] == 0;
}

long match(char *s, char *p)
{
    long i;
    i = 0;
    while (p[i]) { if (s[i] != p[i]) return 0; i++; }
    return 1;
}

long app(char *dst, long at, long cap, char *s)
{
    long i;
    i = 0;
    while (s[i] && at < cap - 1) { dst[at] = s[i]; at++; i++; }
    dst[at] = 0;
    return at;
}

void write_str(char *s)
{
    sys_write(1, s, slen(s));
}

long read_all(char *p, char *buf, long cap)
{
    long fd;
    long tot;
    long g;
    fd = sys_open(p, 0, 0);
    if (fd < 0) return -1;
    tot = 0;
    while (tot < cap - 1) {
        g = sys_read(fd, buf + tot, cap - 1 - tot);
        if (g < 0) { sys_close(fd); return -1; }
        if (g == 0) break;
        tot += g;
    }
    sys_close(fd);
    buf[tot] = 0;
    return tot;
}

long split_pipe(char *line, long llen, long idx, char *dst, long cap)
{
    long p;
    long cur;
    long o;
    p = 0;
    cur = 0;
    while (p < llen && cur < idx) {
        if (p + 2 < llen && line[p] == 32 && line[p + 1] == 124 && line[p + 2] == 32) {
            cur++;
            p += 3;
        } else p++;
    }
    if (cur != idx) { dst[0] = 0; return 0; }
    o = 0;
    while (p < llen) {
        if (p + 2 < llen && line[p] == 32 && line[p + 1] == 124 && line[p + 2] == 32) break;
        if (o < cap - 1) { dst[o] = line[p]; o++; }
        p++;
    }
    dst[o] = 0;
    return o;
}

long is_seen(char *addr)
{
    long i;
    i = 0;
    while (i < n_seen) {
        if (seq(seen_addrs + seen_off[i], addr)) return 1;
        i++;
    }
    return 0;
}

void mark_seen(char *addr)
{
    if (is_seen(addr)) return;
    if (n_seen >= 4096) return;
    seen_off[n_seen] = seen_used;
    seen_used = app(seen_addrs, seen_used, 262144, addr) + 1;
    n_seen++;
}

long check_recipe_chars(char *frame_str, char *addr, char *ext)
{
    long at;
    long n;
    long p;
    long lend;
    long lp;
    char tok[64];
    long ti;

    at = 0;
    at = app(pathbuf, at, 8192, lib_root);
    if (at > 0 && pathbuf[at - 1] != 47) at = app(pathbuf, at, 8192, "/");
    at = app(pathbuf, at, 8192, "sight/");
    at = app(pathbuf, at, 8192, addr);
    app(pathbuf, at, 8192, ext);
    n = read_all(pathbuf, recipe, 65536);
    if (n <= 0) return -1;

    p = 0;
    while (p < n) {
        lend = p;
        while (lend < n && recipe[lend] != 10) lend++;
        if (match(recipe + p, "char ")) {
            lp = p + 5;
            while (lp < lend && (recipe[lp] == 32 || recipe[lp] == 9)) lp++;
            ti = 0;
            while (lp < lend && recipe[lp] != 32 && recipe[lp] != 9 && recipe[lp] != 13) {
                if (ti < 63) { tok[ti] = recipe[lp]; ti++; }
                lp++;
            }
            tok[ti] = 0;
            if (tok[0] == 64 && tok[1]) {
                if (!is_seen(tok + 1)) {
                    write_str("VIOLATION frame_");
                    write_str(frame_str);
                    write_str(".ppm (");
                    write_str(addr);
                    write_str("): untaught char ");
                    write_str(tok);
                    write_str("\n");
                    return -1;
                }
            }
        }
        p = lend + 1;
    }
    return 0;
}

long main(void)
{
    struct kct_obj a1;
    struct kct_obj a2;
    long at;
    long n;
    long p;
    long lend;
    long llen;
    long frames;
    char f_num[32];
    char f_addr[64];
    char f_sight[32];

    if (kct_argc() != 3) return 2;
    a1.base = lib_root; a1.cap = 4096;
    a2.base = play_dir; a2.cap = 4096;
    if (kct_arg(1, &a1) <= 0 || lib_root[0] != 47) return 2;
    if (kct_arg(2, &a2) <= 0 || play_dir[0] != 47) return 2;

    at = 0;
    at = app(pathbuf, at, 8192, play_dir);
    if (at > 0 && pathbuf[at - 1] != 47) at = app(pathbuf, at, 8192, "/");
    app(pathbuf, at, 8192, "PLAYLIST.txt");
    n = read_all(pathbuf, playbuf, 1048576);
    if (n <= 0) return 1;

    n_seen = 0;
    seen_used = 0;
    frames = 0;
    p = 0;
    while (p < n) {
        lend = p;
        while (lend < n && playbuf[lend] != 10) lend++;
        llen = lend - p;
        if (llen > 0) {
            split_pipe(playbuf + p, llen, 0, f_num, 32);
            split_pipe(playbuf + p, llen, 1, f_addr, 64);
            split_pipe(playbuf + p, llen, 3, f_sight, 32);
            mark_seen(f_addr);
            if (seq(f_sight, "word")) {
                if (check_recipe_chars(f_num, f_addr, ".word") < 0) return 1;
            } else if (seq(f_sight, "card")) {
                if (check_recipe_chars(f_num, f_addr, ".card") < 0) return 1;
            }
            frames++;
        }
        p = lend + 1;
    }

    write_str("OK: checked ");
    f_num[0] = 0;
    {
        char tmp[32];
        long k;
        long v;
        v = frames; k = 0;
        if (v == 0) { tmp[k] = 48; k++; }
        while (v > 0) { tmp[k] = 48 + (v % 10); v = v / 10; k++; }
        at = 0;
        while (k > 0) { k--; f_num[at] = tmp[k]; at++; }
        f_num[at] = 0;
    }
    write_str(f_num);
    write_str(" frames, 0 untaught-character violations\n");
    return 0;
}
