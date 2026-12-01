/* kct_billboard.c - Pure KCT C99 pointer-following billboard renderer & lesson player (Ocean 1).
 *
 * Modes:
 *   1. kct_billboard <abs lib root> <address> <abs out.ppm>
 *   2. kct_billboard <abs lib root> <shape_address> <color_address> <abs out.ppm>
 *   3. kct_billboard play <abs lib root> <lesson number> <abs out dir>
 *
 * Exit codes: 0 ok, 1 refused, 2 usage.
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

/* TIMING CONSTANTS (PROPOSED - the Architect decides; all in one place) */
long timing_slots_per_beat;
long timing_item_beats;
long timing_color_flash_slots;
long timing_flash_hold_slots;
long timing_flash_fade_slots;

/* PAPER RULE (in one place): white paper (255,255,255); for white ink, black paper (0,0,0) */
void shape_paper(long ir, long ig, long ib, long *pr, long *pg, long *pb)
{
    if (ir == 255 && ig == 255 && ib == 255) {
        *pr = 0; *pg = 0; *pb = 0;
    } else {
        *pr = 255; *pg = 255; *pb = 255;
    }
}

char lib_root[4096];
char addr_arg[256];
char color_arg[256];
char out_path[4096];
char pathbuf[8192];

char recipe[65536];
char auxbuf[8192];
char picture[65536];
char pixels[1048576];
char outbuf[1048576];
char idxbuf[1048576];
char playbuf[1048576];
long playlen;

/* Card state */
long cw;
long ch;
long bg_r;
long bg_g;
long bg_b;
long n_dots;
char dot_addrs[8192];
long dot_aoff[512];
char dcol_addrs[8192];
long dcol_aoff[512];
long dot_cx[512];
long dot_cy[512];
long has_text;
long t_anchor;
long t_base;
long n_chars;
long ch_space[128];
char ch_addrs[4096];
long ch_aoff[128];

long slen(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    return n;
}

long match(char *s, char *p)
{
    long i;
    i = 0;
    while (p[i]) {
        if (s[i] != p[i]) return 0;
        i++;
    }
    return 1;
}

long seq(char *a, char *b)
{
    long i;
    i = 0;
    while (a[i] && b[i] && a[i] == b[i]) i++;
    return a[i] == 0 && b[i] == 0;
}

long app(char *dst, long at, long cap, char *s)
{
    long i;
    i = 0;
    while (s[i] && at < cap - 1) {
        dst[at] = s[i];
        at++;
        i++;
    }
    dst[at] = 0;
    return at;
}

long appn(char *dst, long at, long cap, long v)
{
    char tmp[32];
    long n;
    if (v < 0) {
        if (at < cap - 1) { dst[at] = 45; at++; }
        v = -v;
    }
    if (v == 0) {
        if (at < cap - 1) { dst[at] = 48; at++; }
        dst[at] = 0;
        return at;
    }
    n = 0;
    while (v > 0 && n < 30) {
        tmp[n] = 48 + (v % 10);
        v = v / 10;
        n++;
    }
    while (n > 0 && at < cap - 1) {
        n--;
        dst[at] = tmp[n];
        at++;
    }
    dst[at] = 0;
    return at;
}

long read_all(char *p, char *buf, long cap)
{
    long fd;
    long total;
    long got;
    fd = sys_open(p, 0, 0);
    if (fd < 0) return -1;
    total = 0;
    while (total < cap - 1) {
        got = sys_read(fd, buf + total, cap - 1 - total);
        if (got < 0) { sys_close(fd); return -1; }
        if (got == 0) break;
        total += got;
    }
    sys_close(fd);
    buf[total] = 0;
    return total;
}

long write_all(char *p, char *buf, long n)
{
    long fd;
    long off;
    long w;
    fd = sys_open(p, 577, 420);
    if (fd < 0) return -1;
    off = 0;
    while (off < n) {
        w = sys_write(fd, buf + off, n - off);
        if (w <= 0) { sys_close(fd); return -1; }
        off += w;
    }
    if (sys_close(fd) < 0) return -1;
    return 0;
}

void build_sight_path(char *addr, char *ext)
{
    long at;
    if (addr[0] == 64) addr++;
    at = 0;
    at = app(pathbuf, at, 8192, lib_root);
    if (at > 0 && pathbuf[at - 1] != 47) at = app(pathbuf, at, 8192, "/");
    at = app(pathbuf, at, 8192, "sight/");
    at = app(pathbuf, at, 8192, addr);
    app(pathbuf, at, 8192, ext);
}

long parse_int_at(char *s, long *pp, long end, long *outv)
{
    long p;
    long v;
    long neg;
    p = *pp;
    while (p < end && (s[p] == 32 || s[p] == 9 || s[p] == 13)) p++;
    neg = 0;
    if (p < end && s[p] == 45) { neg = 1; p++; }
    if (p >= end || s[p] < 48 || s[p] > 57) return -1;
    v = 0;
    while (p < end && s[p] >= 48 && s[p] <= 57) {
        v = v * 10 + (s[p] - 48);
        p++;
    }
    if (neg) v = -v;
    *pp = p;
    *outv = v;
    return 0;
}

long parse_tok_at(char *s, long *pp, long end, char *dst, long cap)
{
    long p;
    long o;
    p = *pp;
    while (p < end && (s[p] == 32 || s[p] == 9 || s[p] == 13)) p++;
    o = 0;
    while (p < end && s[p] != 32 && s[p] != 9 && s[p] != 13 && s[p] != 10) {
        if (o < cap - 1) { dst[o] = s[p]; o++; }
        p++;
    }
    dst[o] = 0;
    *pp = p;
    return o;
}

long write_ppm(char *dst_file, long w, long h)
{
    long hlen;
    long pbytes;
    long i;
    hlen = 0;
    hlen = app(outbuf, hlen, 64, "P6\n");
    hlen = appn(outbuf, hlen, 64, w);
    hlen = app(outbuf, hlen, 64, " ");
    hlen = appn(outbuf, hlen, 64, h);
    hlen = app(outbuf, hlen, 64, "\n255\n");
    pbytes = w * h * 3;
    if (hlen + pbytes > 1048576) return -1;
    i = 0;
    while (i < pbytes) {
        outbuf[hlen + i] = pixels[i];
        i++;
    }
    return write_all(dst_file, outbuf, hlen + pbytes);
}

void fill_bg(long w, long h, long r, long g, long b)
{
    long i;
    long n;
    n = w * h;
    i = 0;
    while (i < n) {
        pixels[3 * i] = r;
        pixels[3 * i + 1] = g;
        pixels[3 * i + 2] = b;
        i++;
    }
}

void set_px(long w, long h, long x, long y, long r, long g, long b)
{
    long off;
    if (x < 0 || x >= w || y < 0 || y >= h) return;
    off = 3 * (y * w + x);
    pixels[off] = r;
    pixels[off + 1] = g;
    pixels[off + 2] = b;
}

void draw_line(long w, long h, long x0, long y0, long x1, long y1, long r, long g, long b)
{
    long dx;
    long dy;
    long sx;
    long sy;
    long err;
    long e2;
    if (x1 >= x0) { dx = x1 - x0; sx = 1; } else { dx = x0 - x1; sx = -1; }
    if (y1 >= y0) { dy = y1 - y0; sy = 1; } else { dy = y0 - y1; sy = -1; }
    err = dx - dy;
    while (1) {
        set_px(w, h, x0, y0, r, g, b);
        if (x0 == x1 && y0 == y1) break;
        e2 = 2 * err;
        if (e2 > -dy) { err = err - dy; x0 = x0 + sx; }
        if (e2 < dx) { err = err + dx; y0 = y0 + sy; }
    }
}

/* ==================== COLOR RESOLVER ==================== */
long resolve_color(char *addr, long depth, long *rr, long *gg, long *bb)
{
    char local[2048];
    char tok[128];
    long n;
    long p;
    long lend;
    long r;
    long g;
    long b;
    long mr;
    long mg;
    long mb;
    long cnt;

    if (depth > 8) return -1;
    build_sight_path(addr, ".color");
    n = read_all(pathbuf, local, 2048);
    if (n <= 0) return -1;
    if (!match(local, "COLOR 1\n")) return -1;
    p = 8;
    lend = p;
    while (lend < n && local[lend] != 10) lend++;
    if (match(local + p, "light ")) {
        p += 6;
        if (parse_int_at(local, &p, lend, rr) < 0 ||
            parse_int_at(local, &p, lend, gg) < 0 ||
            parse_int_at(local, &p, lend, bb) < 0) return -1;
        if (*rr < 0 || *rr > 255 || *gg < 0 || *gg > 255 || *bb < 0 || *bb > 255) return -1;
        return 0;
    }
    if (match(local + p, "mix ")) {
        p += 4;
        mr = 0; mg = 0; mb = 0; cnt = 0;
        while (parse_tok_at(local, &p, lend, tok, 128) > 0) {
            if (tok[0] != 64 || !tok[1]) return -1;
            if (resolve_color(tok + 1, depth + 1, &r, &g, &b) < 0) return -1;
            if (r > mr) mr = r;
            if (g > mg) mg = g;
            if (b > mb) mb = b;
            cnt++;
        }
        if (cnt == 0) return -1;
        *rr = mr; *gg = mg; *bb = mb;
        return 0;
    }
    return -1;
}

/* ==================== DOT RESOLVER & RENDERER ==================== */
long resolve_dot_radius(char *addr, long *rad)
{
    long n;
    long p;
    long lend;
    build_sight_path(addr, ".dot");
    n = read_all(pathbuf, auxbuf, 4096);
    if (n <= 0) return -1;
    if (!match(auxbuf, "DOT 1\n")) return -1;
    p = 6;
    lend = p;
    while (lend < n && auxbuf[lend] != 10) lend++;
    if (!match(auxbuf + p, "radius ")) return -1;
    p += 7;
    if (parse_int_at(auxbuf, &p, lend, rad) < 0 || *rad <= 0) return -1;
    return 0;
}

long render_dot(char *addr)
{
    long rad;
    long x;
    long y;
    long dx;
    long dy;
    long r2;
    if (resolve_dot_radius(addr, &rad) < 0) return -1;
    cw = 100; ch = 100;
    /* sctep 001 ON/OFF: OFF (0,0,0) dot on ON (255,255,255) paper */
    fill_bg(100, 100, 255, 255, 255);
    r2 = (2 * rad) * (2 * rad);
    y = 0;
    while (y < 100) {
        dy = 2 * y + 1 - 100;
        x = 0;
        while (x < 100) {
            dx = 2 * x + 1 - 100;
            if (dx * dx + dy * dy <= r2) set_px(100, 100, x, y, 0, 0, 0);
            x++;
        }
        y++;
    }
    return 0;
}

/* ==================== LEVEL RESOLVER & RENDERER ==================== */
/* Resolves (nx, ny, nz) recursively from LEVEL 1 recipes */
long resolve_level_dims(char *addr, long depth, long *nx, long *ny, long *nz)
{
    char local[1024];
    char tok[64];
    char aaddr[64];
    char axis[16];
    long n;
    long p;
    long lend;
    long cnt;
    long cx;
    long cy;
    long cz;

    if (depth > 16) return -1;
    build_sight_path(addr, ".level");
    n = read_all(pathbuf, local, 1024);
    if (n <= 0) return -1;
    if (!match(local, "LEVEL 1\n")) return -1;
    p = 8;
    lend = p;
    while (lend < n && local[lend] != 10) lend++;
    if (parse_tok_at(local, &p, lend, tok, 64) <= 0) return -1;
    if (seq(tok, "unit")) {
        *nx = 1; *ny = 1; *nz = 1;
        return 0;
    }
    if (seq(tok, "repeat")) {
        if (parse_int_at(local, &p, lend, &cnt) < 0 || cnt <= 0) return -1;
        if (parse_tok_at(local, &p, lend, aaddr, 64) <= 0 || aaddr[0] != 64) return -1;
        if (parse_tok_at(local, &p, lend, tok, 64) <= 0 || !seq(tok, "along")) return -1;
        if (parse_tok_at(local, &p, lend, axis, 16) <= 0) return -1;
        if (resolve_level_dims(aaddr + 1, depth + 1, &cx, &cy, &cz) < 0) return -1;
        if (seq(axis, "x")) { *nx = cx * cnt; *ny = cy; *nz = cz; return 0; }
        if (seq(axis, "y")) { *nx = cx; *ny = cy * cnt; *nz = cz; return 0; }
        if (seq(axis, "z")) { *nx = cx; *ny = cy; *nz = cz * cnt; return 0; }
    }
    return -1;
}

void draw_box_outline(long w, long h, long x0, long y0, long x1, long y1)
{
    long x;
    long y;
    x = x0;
    while (x <= x1) { set_px(w, h, x, y0, 0, 0, 0); set_px(w, h, x, y1, 0, 0, 0); x++; }
    y = y0;
    while (y <= y1) { set_px(w, h, x0, y, 0, 0, 0); set_px(w, h, x1, y, 0, 0, 0); y++; }
}

long render_level(char *addr)
{
    long nx;
    long ny;
    long nz;
    long x;
    long y;
    long z;
    long ox;
    long oy;
    long bx;
    long by;
    long bz;
    long fx0;
    long fy0;
    long fx1;
    long fy1;
    long maxd;

    if (resolve_level_dims(addr, 0, &nx, &ny, &nz) < 0) return -1;
    cw = 100; ch = 100;
    /* sctep 001 ON/OFF: black (0,0,0) ink on white (255,255,255) paper */
    fill_bg(100, 100, 255, 255, 255);

    if (nx <= 10 && ny <= 10 && nz == 1) {
        /* unit (1x1x1), rod (10x1x1), flat (10x10x1):
         * Each cell is an 8x8 square outline spaced on a 10px grid (2px gap between cells)
         * so every cell is a distinct visible face (1, 10, 100). */
        ox = (100 - nx * 10) / 2;
        oy = (100 - ny * 10) / 2;
        y = 0;
        while (y < ny) {
            x = 0;
            while (x < nx) {
                draw_box_outline(100, 100, ox + x * 10 + 1, oy + y * 10 + 1, ox + x * 10 + 8, oy + y * 10 + 8);
                x++;
            }
            y++;
        }
        return 0;
    }

    if (nx == 10 && ny == 10 && nz == 10) {
        /* cube (10x10x10):
         * Fixed whole-number oblique projection: each z step moves (+1, -1) pixel;
         * x step = 10 px, y step = 10 px -> pixel (x*10 + z, y*10 + (9 - z)).
         * Bijective on 100x100: all 1,000 cells are distinct visible pixels with zero overlap. */
        z = 0;
        while (z < 10) {
            y = 0;
            while (y < 10) {
                x = 0;
                while (x < 10) {
                    set_px(100, 100, x * 10 + z, y * 10 + (9 - z), 0, 0, 0);
                    x++;
                }
                y++;
            }
            z++;
        }
        return 0;
    }

    /* Levels above cube (ten thousand .. billion):
     * Draw proportional 3D oblique outline box only (z step = +1/2 right, -1/2 up). */
    maxd = nx;
    if (ny > maxd) maxd = ny;
    if (nz > maxd) maxd = nz;
    bx = (nx * 56) / maxd;
    by = (ny * 56) / maxd;
    bz = (nz * 28) / maxd;
    if (bx < 8) bx = 8;
    if (by < 8) by = 8;
    if (bz < 4) bz = 4;
    fx0 = (100 - (bx + bz)) / 2;
    fy1 = (100 + (by + bz)) / 2;
    fx1 = fx0 + bx;
    fy0 = fy1 - by;
    /* Front face */
    draw_box_outline(100, 100, fx0, fy0, fx1, fy1);
    /* Back face shifted (+bz, -bz) */
    draw_box_outline(100, 100, fx0 + bz, fy0 - bz, fx1 + bz, fy1 - bz);
    /* Four connecting depth edges */
    draw_line(100, 100, fx0, fy0, fx0 + bz, fy0 - bz, 0, 0, 0);
    draw_line(100, 100, fx1, fy0, fx1 + bz, fy0 - bz, 0, 0, 0);
    draw_line(100, 100, fx0, fy1, fx0 + bz, fy1 - bz, 0, 0, 0);
    draw_line(100, 100, fx1, fy1, fx1 + bz, fy1 - bz, 0, 0, 0);
    return 0;
}

/* ==================== INTEGER SIN/COS (TO 2^30) & SHAPE RENDERER ==================== */
/* Exact 64-bit integer Taylor series on x in [0, pi/2] scaled by 2^30 = 1073741824.
 * pi * 2^30 = 3373259426, pi/2 * 2^30 = 1686629713, 2*pi * 2^30 = 6746518852.
 */
long q30;
long pi_q30;
long halfpi_q30;
long twopi_q30;

long mul_q30(long a, long b)
{
    /* Rounded (a * b) / 2^30; |a|, |b| <= 2^31 -> |a*b| <= 2^62 fits signed 64-bit */
    long p;
    p = a * b;
    if (p >= 0) return (p + 536870912) / q30;
    return -((-p + 536870912) / q30);
}

/* x in [0, halfpi_q30] */
long sin_q1(long x)
{
    long x2;
    long term;
    long sum;
    long k;
    x2 = mul_q30(x, x);
    sum = x;
    term = x;
    k = 1;
    while (k <= 7) {
        term = -mul_q30(term, x2) / ((2 * k) * (2 * k + 1));
        sum = sum + term;
        k++;
    }
    return sum;
}

long cos_q1(long x)
{
    long x2;
    long term;
    long sum;
    long k;
    x2 = mul_q30(x, x);
    sum = q30;
    term = q30;
    k = 1;
    while (k <= 7) {
        term = -mul_q30(term, x2) / ((2 * k - 1) * (2 * k));
        sum = sum + term;
        k++;
    }
    return sum;
}

/* Exact symmetric sin/cos for any angle a in [0, twopi_q30] */
void sincos_q30(long a, long *s_out, long *c_out)
{
    while (a < 0) a = a + twopi_q30;
    while (a >= twopi_q30) a = a - twopi_q30;
    if (a <= halfpi_q30) {
        *s_out = sin_q1(a);
        *c_out = cos_q1(a);
    } else if (a <= pi_q30) {
        *s_out = sin_q1(pi_q30 - a);
        *c_out = -cos_q1(pi_q30 - a);
    } else if (a <= pi_q30 + halfpi_q30) {
        *s_out = -sin_q1(a - pi_q30);
        *c_out = -cos_q1(a - pi_q30);
    } else {
        *s_out = -sin_q1(twopi_q30 - a);
        *c_out = cos_q1(twopi_q30 - a);
    }
}

long render_shape(char *addr, long ir, long ig, long ib)
{
    long n;
    long p;
    long lend;
    long sides;
    long pr;
    long pg;
    long pb;
    long vx[64];
    long vy[64];
    long j;
    long k;
    long a;
    long sa;
    long ca;
    long x;
    long y;
    long px2;
    long py2;
    long inside;
    long ax;
    long ay;
    long bx;
    long by;
    long ex;
    long ey;
    long dx;
    long dy;
    long cross;
    long sc;

    build_sight_path(addr, ".shape");
    n = read_all(pathbuf, auxbuf, 4096);
    if (n <= 0) return -1;
    if (!match(auxbuf, "SHAPE 1\n")) return -1;
    p = 8;
    lend = p;
    while (lend < n && auxbuf[lend] != 10) lend++;
    if (!match(auxbuf + p, "sides ")) return -1;
    p += 6;
    if (parse_int_at(auxbuf, &p, lend, &sides) < 0 || sides < 3 || sides > 60) return -1;

    /* sccale coordinates to fixed-point unit S = 65536 (pixel-edge coords * 65536).
     * Center = (50 * sc, 50 * sc), R = 45 * sc.
     * Exact left-right mirror symmetry: enforce mirror pairs vx[m] = 100*S - vx[j], vy[m] = vy[j]. */
    sc = 65536;
    j = 0;
    while (j < sides) {
        if ((sides % 2) == 0) a = (twopi_q30 * j + pi_q30) / sides;
        else a = (twopi_q30 * j) / sides;
        sincos_q30(a, &sa, &ca);
        vx[j] = 50 * sc + (45 * sc * sa) / q30;
        vy[j] = 50 * sc - (45 * sc * ca) / q30;
        j++;
    }
    /* Enforce exact bit-identical left-right symmetry on mirror pairs */
    if ((sides % 2) == 1) {
        vx[0] = 50 * sc;
        j = 1;
        while (j <= sides / 2) {
            k = sides - j;
            vx[k] = 100 * sc - vx[j];
            vy[k] = vy[j];
            j++;
        }
    } else {
        j = 0;
        while (j < sides / 2) {
            k = sides - 1 - j;
            vx[k] = 100 * sc - vx[j];
            vy[k] = vy[j];
            j++;
        }
    }

    cw = 100; ch = 100;
    shape_paper(ir, ig, ib, &pr, &pg, &pb);
    fill_bg(100, 100, pr, pg, pb);

    /* Vertices go clockwise in screen coords (x right, y down):
     * A point P is inside or on convex CW polygon iff for every edge A->B,
     * (B.x - A.x)*(P.y - A.y) - (B.y - A.y)*(P.x - A.x) >= 0.
     * Downscale coords by 256 (unit = 256 per pixel -> max coord = 25600, max product = 6.5e8 << 2^62). */
    j = 0;
    while (j < sides) {
        vx[j] = vx[j] / 256;
        vy[j] = vy[j] / 256;
        j++;
    }
    /* Re-enforce exact mirror symmetry after /256 */
    if ((sides % 2) == 1) {
        vx[0] = 50 * 256;
        j = 1;
        while (j <= sides / 2) {
            k = sides - j;
            vx[k] = 100 * 256 - vx[j];
            vy[k] = vy[j];
            j++;
        }
    } else {
        j = 0;
        while (j < sides / 2) {
            k = sides - 1 - j;
            vx[k] = 100 * 256 - vx[j];
            vy[k] = vy[j];
            j++;
        }
    }

    y = 0;
    while (y < 100) {
        py2 = y * 256 + 128;
        x = 0;
        while (x < 100) {
            px2 = x * 256 + 128;
            inside = 1;
            j = 0;
            while (j < sides) {
                k = j + 1;
                if (k == sides) k = 0;
                ax = vx[j]; ay = vy[j];
                bx = vx[k]; by = vy[k];
                ex = bx - ax; ey = by - ay;
                dx = px2 - ax; dy = py2 - ay;
                cross = ex * dy - ey * dx;
                if (cross < 0) { inside = 0; break; }
                j++;
            }
            if (inside) set_px(100, 100, x, y, ir, ig, ib);
            x++;
        }
        y++;
    }
    return 0;
}

/* ==================== PPM GLYPH LOADER & WORD RENDERER ==================== */
long ws(long c)
{
    return c == 32 || c == 9 || c == 13 || c == 10;
}

long pic_pos;
long pic_number(void)
{
    long v;
    while (ws(picture[pic_pos] & 255) || (picture[pic_pos] & 255) == 35) {
        if ((picture[pic_pos] & 255) == 35) {
            while (picture[pic_pos] != 0 && picture[pic_pos] != 10) pic_pos++;
        } else pic_pos++;
    }
    v = 0;
    if (picture[pic_pos] < 48 || picture[pic_pos] > 57) return -1;
    while (picture[pic_pos] >= 48 && picture[pic_pos] <= 57) {
        v = v * 10 + (picture[pic_pos] - 48);
        if (v > 32767) return -1;
        pic_pos++;
    }
    return v;
}

long load_glyph_ppm(char *addr, long *gw_out, long *gh_out)
{
    long n;
    long gw;
    long gh;
    build_sight_path(addr, ".ppm");
    n = read_all(pathbuf, picture, 65536);
    if (n <= 0) return -1;
    if (!match(picture, "P6") || !ws(picture[2] & 255)) return -1;
    pic_pos = 2;
    gw = pic_number();
    gh = pic_number();
    if (gw <= 0 || gh <= 0 || pic_number() != 255 || !ws(picture[pic_pos] & 255)) return -1;
    pic_pos++;
    if (n - pic_pos != gw * gh * 3) return -1;
    *gw_out = gw;
    *gh_out = gh;
    return 0;
}

long render_word(long rlen)
{
    long p;
    long lend;
    long n_w;
    long i;
    long x;
    long y;
    long gw;
    long gh;
    long cell;
    long ox;
    long oy;
    long src;
    char waddrs[2048];
    long woff[64];
    long wa_len;
    char tok[64];

    if (!match(recipe, "WORD 1\n")) return -1;
    p = 7;
    n_w = 0;
    wa_len = 0;
    while (p < rlen) {
        lend = p;
        while (lend < rlen && recipe[lend] != 10) lend++;
        if (lend > p) {
            if (!match(recipe + p, "char ")) return -1;
            p += 5;
            if (parse_tok_at(recipe, &p, lend, tok, 64) <= 0 || tok[0] != 64 || !tok[1]) return -1;
            if (n_w >= 64) return -1;
            woff[n_w] = wa_len;
            wa_len = app(waddrs, wa_len, 2048, tok + 1) + 1;
            n_w++;
        }
        p = lend + 1;
    }
    if (n_w == 0) return -1;

    cw = 100; ch = 100;
    /* scame dark slate background as glyphs (15, 23, 42) */
    fill_bg(100, 100, 15, 23, 42);
    cell = 100 / n_w;
    if (cell < 1) cell = 1;
    ox = (100 - n_w * cell) / 2;
    oy = (100 - cell) / 2;
    i = 0;
    while (i < n_w) {
        if (load_glyph_ppm(waddrs + woff[i], &gw, &gh) < 0) return -1;
        y = 0;
        while (y < cell) {
            x = 0;
            while (x < cell) {
                src = pic_pos + 3 * ((y * gh / cell) * gw + (x * gw / cell));
                set_px(100, 100, ox + i * cell + x, oy + y,
                       picture[src] & 255, picture[src + 1] & 255, picture[src + 2] & 255);
                x++;
            }
            y++;
        }
        i++;
    }
    return 0;
}

/* ==================== CARD RENDERER ==================== */
long draw_card_glyph(char *addr, long left)
{
    long gw;
    long gh;
    long x;
    long y;
    long top;
    long dst;
    long src;
    if (load_glyph_ppm(addr, &gw, &gh) < 0) return -1;
    top = t_base - 30;
    y = 0;
    while (y < 30) {
        x = 0;
        while (x < 18) {
            if (left + x >= 0 && left + x < cw && top + y >= 0 && top + y < ch) {
                dst = 3 * ((top + y) * cw + left + x);
                src = pic_pos + 3 * ((y * gh / 30) * gw + x * gw / 18);
                pixels[dst] = picture[src];
                pixels[dst + 1] = picture[src + 1];
                pixels[dst + 2] = picture[src + 2];
            }
            x++;
        }
        y++;
    }
    return 0;
}

long render_card(long rlen)
{
    long p;
    long lend;
    long da_off;
    long dca_off;
    long ca_off;
    long i;
    long x;
    long y;
    long rad;
    long dr;
    long dg;
    long db;
    long dx;
    long dy;
    long r2;
    char tok[128];
    char tok2[128];

    if (!match(recipe, "CARD 1\n")) return -1;
    cw = 0; ch = 0; bg_r = 0; bg_g = 0; bg_b = 0;
    n_dots = 0; da_off = 0; dca_off = 0;
    has_text = 0; n_chars = 0; ca_off = 0;

    p = 7;
    while (p < rlen) {
        lend = p;
        while (lend < rlen && recipe[lend] != 10) lend++;
        if (lend > p) {
            if (match(recipe + p, "size ")) {
                p += 5;
                if (parse_int_at(recipe, &p, lend, &cw) < 0 ||
                    parse_int_at(recipe, &p, lend, &ch) < 0) return -1;
            } else if (match(recipe + p, "background ")) {
                p += 11;
                if (parse_int_at(recipe, &p, lend, &bg_r) < 0 ||
                    parse_int_at(recipe, &p, lend, &bg_g) < 0 ||
                    parse_int_at(recipe, &p, lend, &bg_b) < 0) return -1;
            } else if (match(recipe + p, "dot ")) {
                p += 4;
                if (n_dots >= 512) return -1;
                if (parse_tok_at(recipe, &p, lend, tok, 128) <= 0 || tok[0] != 64) return -1;
                if (parse_tok_at(recipe, &p, lend, tok2, 128) <= 0 || tok2[0] != 64) return -1;
                if (parse_int_at(recipe, &p, lend, &dot_cx[n_dots]) < 0 ||
                    parse_int_at(recipe, &p, lend, &dot_cy[n_dots]) < 0) return -1;
                dot_aoff[n_dots] = da_off;
                da_off = app(dot_addrs, da_off, 8192, tok + 1) + 1;
                dcol_aoff[n_dots] = dca_off;
                dca_off = app(dcol_addrs, dca_off, 8192, tok2 + 1) + 1;
                n_dots++;
            } else if (match(recipe + p, "text ")) {
                p += 5;
                if (parse_int_at(recipe, &p, lend, &t_anchor) < 0 ||
                    parse_int_at(recipe, &p, lend, &t_base) < 0) return -1;
                has_text = 1;
            } else if (match(recipe + p, "space") && lend - p == 5) { if (n_chars >= 128) return -1; ch_space[n_chars] = 1; ch_aoff[n_chars] = 0; n_chars++; } else if (match(recipe + p, "char ")) {
                p += 5;
                if (n_chars >= 128) return -1;
                if (parse_tok_at(recipe, &p, lend, tok, 128) <= 0) return -1;
                if (seq(tok, "space")) {
                    ch_space[n_chars] = 1;
                    ch_aoff[n_chars] = 0;
                } else {
                    if (tok[0] != 64 || !tok[1]) return -1;
                    ch_space[n_chars] = 0;
                    ch_aoff[n_chars] = ca_off;
                    ca_off = app(ch_addrs, ca_off, 4096, tok + 1) + 1;
                }
                n_chars++;
            } else return -1;
        }
        p = lend + 1;
    }
    if (cw <= 0 || ch <= 0 || cw * ch * 3 > 1048500) return -1;
    fill_bg(cw, ch, bg_r, bg_g, bg_b);

    i = 0;
    while (i < n_dots) {
        if (resolve_dot_radius(dot_addrs + dot_aoff[i], &rad) < 0) return -1;
        if (resolve_color(dcol_addrs + dcol_aoff[i], 0, &dr, &dg, &db) < 0) return -1;
        r2 = (2 * rad) * (2 * rad);
        y = dot_cy[i] - rad - 1;
        if (y < 0) y = 0;
        while (y <= dot_cy[i] + rad + 1 && y < ch) {
            dy = 2 * y + 1 - 2 * dot_cy[i];
            x = dot_cx[i] - rad - 1;
            if (x < 0) x = 0;
            while (x <= dot_cx[i] + rad + 1 && x < cw) {
                dx = 2 * x + 1 - 2 * dot_cx[i];
                if (dx * dx + dy * dy <= r2) set_px(cw, ch, x, y, dr, dg, db);
                x++;
            }
            y++;
        }
        i++;
    }

    if (has_text) {
        i = 0;
        while (i < n_chars) {
            if (!ch_space[i]) {
                if (draw_card_glyph(ch_addrs + ch_aoff[i], t_anchor - 9 * n_chars + 18 * i) < 0) return -1;
            }
            i++;
        }
    }
    return 0;
}

/* ==================== UNIFIED SINGLE-ITEM DISPATCHER ==================== */
long render_off_to_file(char *dst_file)
{
    cw = 100; ch = 100;
    fill_bg(100, 100, 0, 0, 0);
    return write_ppm(dst_file, 100, 100);
}

long render_flash_slot_to_file(char *addr, long slot, char *dst_file)
{
    long rr;
    long gg;
    long bb;
    long rem;
    if (resolve_color(addr, 0, &rr, &gg, &bb) < 0) return -1;
    if (slot > timing_flash_hold_slots) {
        rem = timing_slots_per_beat - slot;
        if (rem < 0) rem = 0;
        rr = (rr * rem) / timing_flash_fade_slots;
        gg = (gg * rem) / timing_flash_fade_slots;
        bb = (bb * rem) / timing_flash_fade_slots;
    }
    cw = 100; ch = 100;
    fill_bg(100, 100, rr, gg, bb);
    return write_ppm(dst_file, 100, 100);
}

long render_item_to_file(char *addr, char *opt_color, char *dst_file)
{
    long n;
    long rr;
    long gg;
    long bb;
    long gw;
    long gh;
    long i;

    /* 1. .card */
    build_sight_path(addr, ".card");
    n = read_all(pathbuf, recipe, 65536);
    if (n > 0) {
        if (render_card(n) < 0) return -1;
        return write_ppm(dst_file, cw, ch);
    }
    /* 2. .color */
    build_sight_path(addr, ".color");
    n = read_all(pathbuf, recipe, 65536);
    if (n > 0) {
        if (resolve_color(addr, 0, &rr, &gg, &bb) < 0) return -1;
        cw = 100; ch = 100;
        fill_bg(100, 100, rr, gg, bb);
        return write_ppm(dst_file, 100, 100);
    }
    /* 3. .dot */
    build_sight_path(addr, ".dot");
    n = read_all(pathbuf, recipe, 65536);
    if (n > 0) {
        if (render_dot(addr) < 0) return -1;
        return write_ppm(dst_file, 100, 100);
    }
    /* 4. .word */
    build_sight_path(addr, ".word");
    n = read_all(pathbuf, recipe, 65536);
    if (n > 0) {
        if (render_word(n) < 0) return -1;
        return write_ppm(dst_file, 100, 100);
    }
    /* 5. .level */
    build_sight_path(addr, ".level");
    n = read_all(pathbuf, recipe, 65536);
    if (n > 0) {
        if (render_level(addr) < 0) return -1;
        return write_ppm(dst_file, 100, 100);
    }
    /* 6. .shape */
    build_sight_path(addr, ".shape");
    n = read_all(pathbuf, recipe, 65536);
    if (n > 0) {
        if (opt_color && opt_color[0]) {
            if (resolve_color(opt_color, 0, &rr, &gg, &bb) < 0) return -1;
        } else {
            rr = 0; gg = 0; bb = 0;
        }
        if (render_shape(addr, rr, gg, bb) < 0) return -1;
        return write_ppm(dst_file, 100, 100);
    }
    /* 7. raw .ppm glyph */
    if (load_glyph_ppm(addr, &gw, &gh) == 0) {
        i = 0;
        while (i < gw * gh * 3) {
            pixels[i] = picture[pic_pos + i];
            i++;
        }
        return write_ppm(dst_file, gw, gh);
    }
    return -1;
}

/* ==================== PLAY MODE ==================== */
/* Parses LIBRARY_INDEX.txt fields separated by " | " */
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

long emit_frame_path(char *dst, long frame_no)
{
    long at;
    at = 0;
    at = app(dst, at, 4096, out_path);
    if (at > 0 && dst[at - 1] != 47) at = app(dst, at, 4096, "/");
    at = app(dst, at, 4096, "frame_");
    at = appn(dst, at, 4096, frame_no);
    app(dst, at, 4096, ".ppm");
    return 0;
}

long run_flash_one(char *c_addr)
{
    long s;
    char fpath[4096];
    s = 1;
    while (s <= timing_slots_per_beat) {
        emit_frame_path(fpath, s);
        if (render_flash_slot_to_file(c_addr, s, fpath) < 0) return 1;
        s++;
    }
    return 0;
}

long run_play(char *lesson_str)
{
    long n;
    long p;
    long lend;
    long llen;
    long frame_no;
    long lsn_len;
    long is_school;
    long is_l0;
    long s;
    long c_idx;
    long n_cols;
    char l3_addrs[256];
    char l3_names[256];
    long l3_aoff[16];
    long l3_noff[16];
    long a_used;
    long n_used;
    char f_addr[64];
    char f_name[128];
    char f_sight[64];
    char f_sound[64];
    char skind[32];
    char snd[64];
    char fpath[4096];
    char *flash_addr;
    long at;

    at = 0;
    at = app(pathbuf, at, 8192, lib_root);
    if (at > 0 && pathbuf[at - 1] != 47) at = app(pathbuf, at, 8192, "/");
    app(pathbuf, at, 8192, "LIBRARY_INDEX.txt");
    n = read_all(pathbuf, idxbuf, 1048576);
    if (n <= 0) return 1;

    /* Collect Lesson 3 color addresses in Lesson 3 order (for Lesson 4 shapes) */
    n_cols = 0; a_used = 0; n_used = 0;
    p = 0;
    while (p < n) {
        lend = p;
        while (lend < n && idxbuf[lend] != 10) lend++;
        llen = lend - p;
        if (llen > 0 && idxbuf[p] == 51 && idxbuf[p + 1] == 46) {
            split_pipe(idxbuf + p, llen, 0, f_addr, 64);
            split_pipe(idxbuf + p, llen, 2, f_name, 128);
            if (n_cols < 16) {
                l3_aoff[n_cols] = a_used;
                a_used = app(l3_addrs, a_used, 256, f_addr) + 1;
                l3_noff[n_cols] = n_used;
                n_used = app(l3_names, n_used, 256, f_name) + 1;
                n_cols++;
            }
        }
        p = lend + 1;
    }

    is_school = seq(lesson_str, "school");
    lsn_len = slen(lesson_str);
    playlen = 0;
    playbuf[0] = 0;
    frame_no = 0;

    p = 0;
    while (p < n) {
        lend = p;
        while (lend < n && idxbuf[lend] != 10) lend++;
        llen = lend - p;
        if (llen > 0 && (is_school || (llen > lsn_len + 1 && match(idxbuf + p, lesson_str) && idxbuf[p + lsn_len] == 46))) {
            split_pipe(idxbuf + p, llen, 0, f_addr, 64);
            split_pipe(idxbuf + p, llen, 2, f_name, 128);
            split_pipe(idxbuf + p, llen, 3, f_sight, 64);
            split_pipe(idxbuf + p, llen, 4, f_sound, 64);

            if (match(f_sight, "sight ")) app(skind, 0, 32, f_sight + 6);
            else app(skind, 0, 32, f_sight);
            if (match(f_sound, "sound ")) {
                if (seq(f_sound + 6, "yes")) app(snd, 0, 64, f_addr);
                else app(snd, 0, 64, f_sound + 6);
            } else app(snd, 0, 64, f_sound);

            is_l0 = (f_addr[0] == 48 && f_addr[1] == 46);

            if (is_l0 && (seq(skind, "color") || skind[0] == 64)) {
                if (skind[0] == 64) flash_addr = skind + 1;
                else flash_addr = f_addr;
                s = 1;
                while (s <= timing_slots_per_beat) {
                    frame_no++;
                    emit_frame_path(fpath, frame_no);
                    if (render_flash_slot_to_file(flash_addr, s, fpath) < 0) return 1;

                    playlen = appn(playbuf, playlen, 1048576, frame_no);
                    playlen = app(playbuf, playlen, 1048576, " | ");
                    playlen = app(playbuf, playlen, 1048576, f_addr);
                    playlen = app(playbuf, playlen, 1048576, " | ");
                    playlen = app(playbuf, playlen, 1048576, f_name);
                    playlen = app(playbuf, playlen, 1048576, " | ");
                    playlen = app(playbuf, playlen, 1048576, skind);
                    playlen = app(playbuf, playlen, 1048576, " | ");
                    playlen = app(playbuf, playlen, 1048576, snd);
                    playlen = app(playbuf, playlen, 1048576, " | ");
                    playlen = appn(playbuf, playlen, 1048576, s);
                    playlen = app(playbuf, playlen, 1048576, "/");
                    playlen = appn(playbuf, playlen, 1048576, timing_slots_per_beat);
                    playlen = app(playbuf, playlen, 1048576, "\n");
                    s++;
                }
            } else if (f_addr[0] == 52 && f_addr[1] == 46 && seq(skind, "shape") && n_cols > 0) {
                /* Lesson 4: play each shape once in every Lesson 3 color */
                c_idx = 0;
                while (c_idx < n_cols) {
                    frame_no++;
                    emit_frame_path(fpath, frame_no);
                    if (render_item_to_file(f_addr, l3_addrs + l3_aoff[c_idx], fpath) < 0) return 1;

                    playlen = appn(playbuf, playlen, 1048576, frame_no);
                    playlen = app(playbuf, playlen, 1048576, " | ");
                    playlen = app(playbuf, playlen, 1048576, f_addr);
                    playlen = app(playbuf, playlen, 1048576, " | ");
                    playlen = app(playbuf, playlen, 1048576, f_name);
                    playlen = app(playbuf, playlen, 1048576, " (");
                    playlen = app(playbuf, playlen, 1048576, l3_names + l3_noff[c_idx]);
                    playlen = app(playbuf, playlen, 1048576, ") | ");
                    playlen = app(playbuf, playlen, 1048576, skind);
                    playlen = app(playbuf, playlen, 1048576, " | ");
                    playlen = app(playbuf, playlen, 1048576, snd);
                    playlen = app(playbuf, playlen, 1048576, " | ");
                    playlen = appn(playbuf, playlen, 1048576, timing_item_beats);
                    playlen = app(playbuf, playlen, 1048576, "\n");
                    c_idx++;
                }
            } else {
                frame_no++;
                emit_frame_path(fpath, frame_no);
                if (seq(skind, "none")) {
                    if (render_off_to_file(fpath) < 0) return 1;
                } else {
                    if (render_item_to_file(f_addr, "", fpath) < 0) return 1;
                }

                playlen = appn(playbuf, playlen, 1048576, frame_no);
                playlen = app(playbuf, playlen, 1048576, " | ");
                playlen = app(playbuf, playlen, 1048576, f_addr);
                playlen = app(playbuf, playlen, 1048576, " | ");
                playlen = app(playbuf, playlen, 1048576, f_name);
                playlen = app(playbuf, playlen, 1048576, " | ");
                playlen = app(playbuf, playlen, 1048576, skind);
                playlen = app(playbuf, playlen, 1048576, " | ");
                playlen = app(playbuf, playlen, 1048576, snd);
                playlen = app(playbuf, playlen, 1048576, " | ");
                if (seq(skind, "color")) {
                    playlen = appn(playbuf, playlen, 1048576, timing_color_flash_slots);
                    playlen = app(playbuf, playlen, 1048576, "/");
                    playlen = appn(playbuf, playlen, 1048576, timing_slots_per_beat);
                } else {
                    playlen = appn(playbuf, playlen, 1048576, timing_item_beats);
                }
                playlen = app(playbuf, playlen, 1048576, "\n");
            }
        }
        p = lend + 1;
    }

    at = 0;
    at = app(fpath, at, 4096, out_path);
    if (at > 0 && fpath[at - 1] != 47) at = app(fpath, at, 4096, "/");
    app(fpath, at, 4096, "PLAYLIST.txt");
    if (write_all(fpath, playbuf, playlen) < 0) return 1;
    return 0;
}

long main(void)
{
    struct kct_obj a1;
    struct kct_obj a2;
    struct kct_obj a3;
    struct kct_obj a4;
    long ac;

    timing_slots_per_beat = 32; timing_item_beats = 1; timing_color_flash_slots = 1; timing_flash_hold_slots = 21; timing_flash_fade_slots = 11; q30 = 1073741824; halfpi_q30 = 1686629713; pi_q30 = halfpi_q30 * 2; twopi_q30 = halfpi_q30 * 4; ac = kct_argc();
    if (ac == 4) {
        a1.base = lib_root; a1.cap = 4096;
        a2.base = addr_arg; a2.cap = 256;
        a3.base = out_path; a3.cap = 4096;
        if (kct_arg(1, &a1) <= 0 || lib_root[0] != 47) return 2;
        if (kct_arg(2, &a2) <= 0) return 2;
        if (kct_arg(3, &a3) <= 0 || out_path[0] != 47) return 2;
        if (render_item_to_file(addr_arg, "", out_path) < 0) return 1;
        return 0;
    }
    if (ac == 5) {
        a1.base = addr_arg; a1.cap = 256;
        if (kct_arg(1, &a1) <= 0) return 2;
        if (seq(addr_arg, "flash")) {
            a2.base = lib_root; a2.cap = 4096;
            a3.base = color_arg; a3.cap = 256;
            a4.base = out_path; a4.cap = 4096;
            if (kct_arg(2, &a2) <= 0 || lib_root[0] != 47) return 2;
            if (kct_arg(3, &a3) <= 0) return 2;
            if (kct_arg(4, &a4) <= 0 || out_path[0] != 47) return 2;
            return run_flash_one(color_arg);
        }
        if (seq(addr_arg, "play")) {
            a2.base = lib_root; a2.cap = 4096;
            a3.base = color_arg; a3.cap = 256;
            a4.base = out_path; a4.cap = 4096;
            if (kct_arg(2, &a2) <= 0 || lib_root[0] != 47) return 2;
            if (kct_arg(3, &a3) <= 0) return 2;
            if (kct_arg(4, &a4) <= 0 || out_path[0] != 47) return 2;
            return run_play(color_arg);
        }
        /* schape + color mode: kct_billboard <abs lib root> <shape_addr> <color_addr> <abs out.ppm> */
        a1.base = lib_root; a1.cap = 4096;
        a2.base = addr_arg; a2.cap = 256;
        a3.base = color_arg; a3.cap = 256;
        a4.base = out_path; a4.cap = 4096;
        if (kct_arg(1, &a1) <= 0 || lib_root[0] != 47) return 2;
        if (kct_arg(2, &a2) <= 0) return 2;
        if (kct_arg(3, &a3) <= 0) return 2;
        if (kct_arg(4, &a4) <= 0 || out_path[0] != 47) return 2;
        if (render_item_to_file(addr_arg, color_arg, out_path) < 0) return 1;
        return 0;
    }
    return 2;
}
