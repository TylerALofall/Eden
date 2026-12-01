/* kct_ocean_check.c - Pure KCT C99 verifier for Ocean 1 Gates 3, 5, 6.
 *
 * Modes:
 *   1. kct_ocean_check level <abs ppm> <expected_cells>
 *      Counts connected black (0,0,0) components on white (255,255,255) 100x100 PPM
 *      (for unit=1, rod=10, flat=100; for cube=1000 counts exact black pixels where no two
 *       overlap, or 4-connected components). Prints count; exits 0 if match else 1.
 *   2. kct_ocean_check color <abs ppm> <r> <g> <b>
 *      Verifies 100x100 P6 PPM has all 10,000 pixels == (r,g,b). Exits 0 if match else 1.
 *   3. kct_ocean_check shape <abs ppm> <ir> <ig> <ib> <pr> <pg> <pb>
 *      Verifies 100x100 P6 PPM has only ink/paper pixels, exact left-right mirror symmetry,
 *      each row has at most one unbroken ink run, and prints ink pixel count. Exits 0 if ok else 1.
 *   4. kct_ocean_check cardcmp <abs billboard.ppm> <abs oracle.ppm>
 *      Verifies billboard.ppm == oracle.ppm byte-for-byte after mapping ONLY oracle pixel
 *      triples (244,63,94) -> (255,0,0) and (34,211,238) -> (0,255,255). Exits 0 if exact else 1.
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

char mode[64];
char path1[4096];
char path2[4096];
char a3[64];
char a4[64];
char a5[64];
char a6[64];
char a7[64];
char a8[64];

char buf1[1048576];
char buf2[1048576];
char vis[10000];
long qx[10000];
long qy[10000];
char out[512];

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
    i = 0;
    v = 0;
    while (s[i] >= 48 && s[i] <= 57) {
        v = v * 10 + (s[i] - 48);
        i++;
    }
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

long read_file(char *p, char *b, long cap)
{
    long fd;
    long tot;
    long g;
    fd = sys_open(p, 0, 0);
    if (fd < 0) return -1;
    tot = 0;
    while (tot < cap) {
        g = sys_read(fd, b + tot, cap - tot);
        if (g < 0) { sys_close(fd); return -1; }
        if (g == 0) break;
        tot += g;
    }
    sys_close(fd);
    return tot;
}

long ppm_hdr_end(char *b, long n)
{
    long p;
    long nl;
    if (n < 15 || b[0] != 80 || b[1] != 54) return -1;
    p = 0;
    nl = 0;
    while (p < n && nl < 3) {
        if (b[p] == 10) nl++;
        p++;
    }
    if (nl != 3) return -1;
    return p;
}

long is_black(char *pix, long x, long y)
{
    long o;
    o = 3 * (y * 100 + x);
    return (pix[o] & 255) == 0 && (pix[o + 1] & 255) == 0 && (pix[o + 2] & 255) == 0;
}

long check_level(long expect)
{
    long n;
    long h;
    long x;
    long y;
    long comps;
    long black_px;
    long head;
    long tail;
    long cx;
    long cy;
    long nx;
    long ny;
    long d;
    long dx[4];
    long dy[4];
    long at;
    long got;

    n = read_file(path1, buf1, 1048576);
    if (n != 30015) return 1;
    h = ppm_hdr_end(buf1, n);
    if (h != 15) return 1;

    dx[0] = 1; dy[0] = 0;
    dx[1] = -1; dy[1] = 0;
    dx[2] = 0; dy[2] = 1;
    dx[3] = 0; dy[3] = -1;

    y = 0;
    while (y < 10000) { vis[y] = 0; y++; }
    comps = 0;
    black_px = 0;
    y = 0;
    while (y < 100) {
        x = 0;
        while (x < 100) {
            if (is_black(buf1 + 15, x, y)) {
                black_px++;
                if (!vis[y * 100 + x]) {
                    comps++;
                    head = 0; tail = 0;
                    vis[y * 100 + x] = 1;
                    qx[tail] = x; qy[tail] = y; tail++;
                    while (head < tail) {
                        cx = qx[head]; cy = qy[head]; head++;
                        d = 0;
                        while (d < 4) {
                            nx = cx + dx[d]; ny = cy + dy[d];
                            if (nx >= 0 && nx < 100 && ny >= 0 && ny < 100 &&
                                !vis[ny * 100 + nx] && is_black(buf1 + 15, nx, ny)) {
                                vis[ny * 100 + nx] = 1;
                                qx[tail] = nx; qy[tail] = ny; tail++;
                            }
                            d++;
                        }
                    }
                }
            }
            x++;
        }
        y++;
    }
    got = comps;
    if (expect == 1000) got = black_px;
    at = 0;
    at = app(out, at, 512, "level_cells=");
    at = appn(out, at, 512, got);
    at = app(out, at, 512, " comps=");
    at = appn(out, at, 512, comps);
    at = app(out, at, 512, " black_px=");
    at = appn(out, at, 512, black_px);
    at = app(out, at, 512, "\n");
    say(out);
    if (got == expect) return 0;
    return 1;
}

long check_color(long r, long g, long b)
{
    long n;
    long i;
    long o;
    n = read_file(path1, buf1, 1048576);
    if (n != 30015 || ppm_hdr_end(buf1, n) != 15) return 1;
    i = 0;
    while (i < 10000) {
        o = 15 + 3 * i;
        if ((buf1[o] & 255) != r || (buf1[o + 1] & 255) != g || (buf1[o + 2] & 255) != b) return 1;
        i++;
    }
    return 0;
}

long check_shape(long ir, long ig, long ib, long pr, long pg, long pb)
{
    long n;
    long x;
    long y;
    long o;
    long m;
    long r;
    long g;
    long b;
    long ink;
    long runs;
    long in_run;
    long sym_ok;
    long run_ok;
    long px_ok;
    long at;

    n = read_file(path1, buf1, 1048576);
    if (n != 30015 || ppm_hdr_end(buf1, n) != 15) return 1;

    ink = 0;
    sym_ok = 1;
    run_ok = 1;
    px_ok = 1;
    y = 0;
    while (y < 100) {
        runs = 0;
        in_run = 0;
        x = 0;
        while (x < 100) {
            o = 15 + 3 * (y * 100 + x);
            m = 15 + 3 * (y * 100 + (99 - x));
            r = buf1[o] & 255; g = buf1[o + 1] & 255; b = buf1[o + 2] & 255;
            if ((buf1[m] & 255) != r || (buf1[m + 1] & 255) != g || (buf1[m + 2] & 255) != b) sym_ok = 0;
            if (r == ir && g == ig && b == ib) {
                ink++;
                if (!in_run) { runs++; in_run = 1; }
            } else if (r == pr && g == pg && b == pb) {
                in_run = 0;
            } else {
                px_ok = 0;
            }
            x++;
        }
        if (runs > 1) run_ok = 0;
        y++;
    }
    at = 0;
    at = app(out, at, 512, "ink=");
    at = appn(out, at, 512, ink);
    at = app(out, at, 512, " sym=");
    at = appn(out, at, 512, sym_ok);
    at = app(out, at, 512, " unbroken=");
    at = appn(out, at, 512, run_ok);
    at = app(out, at, 512, " colors_ok=");
    at = appn(out, at, 512, px_ok);
    at = app(out, at, 512, "\n");
    say(out);
    if (sym_ok && run_ok && px_ok && ink > 0) return 0;
    return 1;
}

long check_cardcmp(void)
{
    long n1;
    long n2;
    long h1;
    long h2;
    long i;
    long r1;
    long g1;
    long b1;
    long r2;
    long g2;
    long b2;

    n1 = read_file(path1, buf1, 1048576);
    n2 = read_file(path2, buf2, 1048576);
    if (n1 <= 0 || n1 != n2) return 1;
    h1 = ppm_hdr_end(buf1, n1);
    h2 = ppm_hdr_end(buf2, n2);
    if (h1 < 0 || h1 != h2) return 1;
    i = 0;
    while (i < h1) {
        if (buf1[i] != buf2[i]) return 1;
        i++;
    }
    i = h1;
    while (i + 2 < n1) {
        r1 = buf1[i] & 255; g1 = buf1[i + 1] & 255; b1 = buf1[i + 2] & 255;
        r2 = buf2[i] & 255; g2 = buf2[i + 1] & 255; b2 = buf2[i + 2] & 255;
        /* Map oracle July dot colors: rose (244,63,94) -> red (255,0,0), cyan (34,211,238) -> cyan (0,255,255) */
        if (r2 == 244 && g2 == 63 && b2 == 94) { r2 = 255; g2 = 0; b2 = 0; }
        else if (r2 == 34 && g2 == 211 && b2 == 238) { r2 = 0; g2 = 255; b2 = 255; }
        if (r1 != r2 || g1 != g2 || b1 != b2) return 1;
        i += 3;
    }
    return 0;
}

long main(void)
{
    struct kct_obj o;
    long ac;
    ac = kct_argc();
    if (ac < 4) return 2;
    o.base = mode; o.cap = 64; if (kct_arg(1, &o) <= 0) return 2;
    o.base = path1; o.cap = 4096; if (kct_arg(2, &o) <= 0) return 2;

    if (seq(mode, "level") && ac == 4) {
        o.base = a3; o.cap = 64; if (kct_arg(3, &o) <= 0) return 2;
        return check_level(pnum(a3));
    }
    if (seq(mode, "color") && ac == 6) {
        o.base = a3; o.cap = 64; kct_arg(3, &o);
        o.base = a4; o.cap = 64; kct_arg(4, &o);
        o.base = a5; o.cap = 64; kct_arg(5, &o);
        return check_color(pnum(a3), pnum(a4), pnum(a5));
    }
    if (seq(mode, "shape") && ac == 9) {
        o.base = a3; o.cap = 64; kct_arg(3, &o);
        o.base = a4; o.cap = 64; kct_arg(4, &o);
        o.base = a5; o.cap = 64; kct_arg(5, &o);
        o.base = a6; o.cap = 64; kct_arg(6, &o);
        o.base = a7; o.cap = 64; kct_arg(7, &o);
        o.base = a8; o.cap = 64; kct_arg(8, &o);
        return check_shape(pnum(a3), pnum(a4), pnum(a5), pnum(a6), pnum(a7), pnum(a8));
    }
    if (seq(mode, "cardcmp") && ac == 4) {
        o.base = path2; o.cap = 4096; if (kct_arg(3, &o) <= 0) return 2;
        return check_cardcmp();
    }
    return 2;
}
