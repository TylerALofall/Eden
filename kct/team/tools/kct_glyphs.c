/* kct_glyphs.c - our own small TrueType reader: draws the 16 characters of the math cards,
 * 0 1 2 3 4 5 6 7 8 9 = + - * / ?, from a TrueType font (DejaVu Sans, free license, kept with its
 * license text in kct/school/fonts/), each as a 100 x 100 raw P6 picture (30,015 bytes - one foot).
 *
 *   kct_glyphs <absolute font path> <absolute output folder>
 *
 * Reads head (unitsPerEm, loca format), hhea and hmtx (advance widths), cmap format 4 (character ->
 * glyph index), loca and glyf (simple glyphs only: a composite glyph among the 16 is refused, named).
 * Quadratic curves are flattened into 16 straight pieces each with whole-number math; the outline is
 * filled by the nonzero rule, sampled at pixel centers, positions kept in 1/256 pixel.
 *
 * ONE SCALE for all 16: the largest advance width and the union of the 16 glyph boxes (lowest yMin to
 * highest yMax) - whichever is larger, E font units - map to 92 pixels (K = 92 x 256 sub-pixels per E
 * font units). Each character's advance box is centered across; the common band yMin..yMax is centered
 * down, so every character keeps the same baseline (a minus sits at its real height).
 *
 * Ink #f8fafc on #0f172a. kct_mathcard has NO see-through color: it copies every pixel of the picture
 * into its 18 x 30 cell. #0f172a is the background of all 3,200 math cards (measured), so the cell's
 * background matches the card's - it is a matching color, not transparency.
 *
 * Writes, whole, into the output folder: <word>.ppm for each character, ITEMS.xml (one item per
 * character in the one item shape), BOXES.txt (each glyph's glyf box in font units and the ink box
 * actually drawn, in pixels, with the numbers to recompute one from the other), MANIFEST.sha256 (the
 * SHA-256 of ITEMS.xml and the 16 pictures, for the CShell's pack). Nothing is written unless all 16
 * are drawn. Exit 0 ok, 1 refused, 2 usage.
 * No standard header, no heap, no float, no struct by value. 7-bit.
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
#include "kct_sha256.c"

char font[1048576];
long fsize;
char fontpath[4096];
char outdir[4096];
char path[8192];
char pics[480240];
char xml[65536];
long xlen;
char boxes[16384];
long blen;
char man[8192];
long mlen;
char note[512];
long nlen;
char digest[32];

long t_head;
long t_hhea;
long t_hmtx;
long t_loca;
long t_glyf;
long t_cmap;
long t_maxp;
long upem;
long locfmt;
long nhm;
long nglyphs;
long cmap4;

char chars[17];
long gidx[16];
long gadv[16];
long gxmin[16];
long gymin[16];
long gxmax[16];
long gymax[16];
long gox[16];
long ink[64];

long npts;
long px[4096];
long py[4096];
long pon[4096];
long endp[512];
long ncont;
char flg[4096];

long nedge;
long ex0[16384];
long ey0[16384];
long ex1[16384];
long ey1[16384];
long ncr;
long crx[2048];
long crd[2048];

long scale_k;
long scale_e;
long band_top;
long band_ymax;

long u8(long at)
{
    return font[at] & 255;
}

long u16(long at)
{
    return u8(at) * 256 + u8(at + 1);
}

long s16(long at)
{
    long v;
    v = u16(at);
    if (v > 32767) v = v - 65536;
    return v;
}

long u32(long at)
{
    return u16(at) * 65536 + u16(at + 2);
}

/* floor division for b > 0, dividing only numbers that are not negative */
long fdiv(long a, long b)
{
    if (a >= 0) return a / b;
    return 0 - ((0 - a + b - 1) / b);
}

long slen(char *s)
{
    long n;
    n = 0;
    while (s[n]) n++;
    return n;
}

long say(char *s)
{
    long n;
    long k;
    n = slen(s);
    while (n > 0) {
        k = sys_write(1, s, n);
        if (k <= 0) return 0;
        s = s + k;
        n = n - k;
    }
    return 1;
}

long refuse(char *why, long c)
{
    char one[2];
    say("kct_glyphs: refused: ");
    say(why);
    if (c) {
        say(" '");
        one[0] = c;
        one[1] = 0;
        say(one);
        say("'");
    }
    say("\n");
    return 1;
}

long has(long at, long n)
{
    return at >= 0 && n >= 0 && at + n <= fsize;
}

/* append helpers: x = ITEMS.xml, b = BOXES.txt, m = MANIFEST.sha256 */
long put(char *dst, long at, long cap, char *s)
{
    while (*s) {
        if (at >= cap - 1) return cap;
        dst[at] = *s;
        at++;
        s++;
    }
    dst[at] = 0;
    return at;
}

long put_num(char *dst, long at, long cap, long v)
{
    char rev[32];
    long i;
    long neg;
    neg = 0;
    if (v < 0) {
        neg = 1;
        v = 0 - v;
    }
    i = 31;
    rev[i] = 0;
    while (1) {
        i--;
        rev[i] = 48 + v % 10;
        v = v / 10;
        if (!v) break;
    }
    if (neg) {
        i--;
        rev[i] = 45;
    }
    return put(dst, at, cap, rev + i);
}

void xs(char *s) { xlen = put(xml, xlen, 65536, s); }
void bs(char *s) { blen = put(boxes, blen, 16384, s); }
void bn(long v) { blen = put_num(boxes, blen, 16384, v); }

long find_table(char *tag)
{
    long n;
    long i;
    long r;
    if (!has(0, 12)) return -1;
    n = u16(4);
    i = 0;
    while (i < n) {
        r = 12 + 16 * i;
        if (!has(r, 16)) return -1;
        if (font[r] == tag[0] && font[r + 1] == tag[1] && font[r + 2] == tag[2] && font[r + 3] == tag[3]) {
            if (!has(u32(r + 8), u32(r + 12))) return -1;
            return u32(r + 8);
        }
        i++;
    }
    return -1;
}

long find_cmap4(void)
{
    long n;
    long i;
    long r;
    long plat;
    long enc;
    long sub;
    long best;
    n = u16(t_cmap + 2);
    best = -1;
    i = 0;
    while (i < n) {
        r = t_cmap + 4 + 8 * i;
        if (!has(r, 8)) return -1;
        plat = u16(r);
        enc = u16(r + 2);
        sub = t_cmap + u32(r + 4);
        if (has(sub, 14) && u16(sub) == 4) {
            if (plat == 3 && enc == 1) return sub;
            if (plat == 0 && best < 0) best = sub;
        }
        i++;
    }
    return best;
}

long glyph_of(long c)
{
    long segx2;
    long seg;
    long i;
    long endc;
    long startc;
    long delta;
    long ro;
    long roat;
    long at;
    long g;
    segx2 = u16(cmap4 + 6);
    seg = segx2 / 2;
    if (!has(cmap4 + 16, 4 * segx2)) return 0;
    i = 0;
    while (i < seg) {
        endc = u16(cmap4 + 14 + 2 * i);
        if (endc >= c) {
            startc = u16(cmap4 + 16 + segx2 + 2 * i);
            if (startc > c) return 0;
            delta = u16(cmap4 + 16 + 2 * segx2 + 2 * i);
            roat = cmap4 + 16 + 3 * segx2 + 2 * i;
            ro = u16(roat);
            if (ro == 0) return (c + delta) % 65536;
            at = roat + ro + 2 * (c - startc);
            if (!has(at, 2)) return 0;
            g = u16(at);
            if (g == 0) return 0;
            return (g + delta) % 65536;
        }
        i++;
    }
    return 0;
}

long glyph_at(long g)
{
    if (locfmt == 0) {
        if (!has(t_loca + 2 * g, 4)) return -1;
        return 2 * u16(t_loca + 2 * g);
    }
    if (!has(t_loca + 4 * g, 8)) return -1;
    return u32(t_loca + 4 * g);
}

long glyph_len(long g)
{
    if (locfmt == 0) return 2 * u16(t_loca + 2 * g + 2) - 2 * u16(t_loca + 2 * g);
    return u32(t_loca + 4 * g + 4) - u32(t_loca + 4 * g);
}

/* read glyph g's points; 0 ok, 1 composite, 2 empty or damaged */
long load_points(long g)
{
    long at;
    long len;
    long nc;
    long i;
    long n;
    long f;
    long rep;
    long v;
    long p;
    at = glyph_at(g);
    if (at < 0) return 2;
    len = glyph_len(g);
    if (len <= 10) return 2;
    at = t_glyf + at;
    if (!has(at, len)) return 2;
    nc = s16(at);
    if (nc < 0) return 1;
    if (nc == 0 || nc > 512) return 2;
    ncont = nc;
    i = 0;
    while (i < nc) {
        endp[i] = u16(at + 10 + 2 * i);
        if (i > 0 && endp[i] <= endp[i - 1]) return 2;
        i++;
    }
    npts = endp[nc - 1] + 1;
    if (npts > 4096) return 2;
    p = at + 10 + 2 * nc;
    p = p + 2 + u16(p);
    n = 0;
    while (n < npts) {
        if (!has(p, 1)) return 2;
        f = u8(p);
        p++;
        flg[n] = f;
        n++;
        if (f & 8) {
            if (!has(p, 1)) return 2;
            rep = u8(p);
            p++;
            while (rep > 0) {
                if (n >= npts) return 2;
                flg[n] = f;
                n++;
                rep--;
            }
        }
    }
    v = 0;
    n = 0;
    while (n < npts) {
        f = flg[n] & 255;
        if (f & 2) {
            if (!has(p, 1)) return 2;
            if (f & 16) v = v + u8(p);
            else v = v - u8(p);
            p++;
        } else if (!(f & 16)) {
            if (!has(p, 2)) return 2;
            v = v + s16(p);
            p = p + 2;
        }
        px[n] = v;
        pon[n] = f & 1;
        n++;
    }
    v = 0;
    n = 0;
    while (n < npts) {
        f = flg[n] & 255;
        if (f & 4) {
            if (!has(p, 1)) return 2;
            if (f & 32) v = v + u8(p);
            else v = v - u8(p);
            p++;
        } else if (!(f & 32)) {
            if (!has(p, 2)) return 2;
            v = v + s16(p);
            p = p + 2;
        }
        py[n] = v;
        n++;
    }
    if (p > at + len) return 2;
    return 0;
}

long add_edge(long x0, long y0, long x1, long y1)
{
    if (y0 == y1) return 1;
    if (nedge >= 16384) return 0;
    ex0[nedge] = x0;
    ey0[nedge] = y0;
    ex1[nedge] = x1;
    ey1[nedge] = y1;
    nedge++;
    return 1;
}

/* a quadratic piece flattened into 16 straight pieces, whole numbers only */
long add_quad(long x0, long y0, long cx, long cy, long x1, long y1)
{
    long i;
    long a;
    long b;
    long lx;
    long ly;
    long nx;
    long ny;
    lx = x0;
    ly = y0;
    i = 1;
    while (i <= 16) {
        a = 16 - i;
        b = i;
        nx = fdiv(a * a * x0 + 2 * a * b * cx + b * b * x1, 256);
        ny = fdiv(a * a * y0 + 2 * a * b * cy + b * b * y1, 256);
        if (i == 16) {
            nx = x1;
            ny = y1;
        }
        if (!add_edge(lx, ly, nx, ny)) return 0;
        lx = nx;
        ly = ny;
        i++;
    }
    return 1;
}

/* the outline as edges in 1/256 pixel, picture rows downward */
long build_edges(long k)
{
    long c;
    long s;
    long e;
    long i;
    long sx;
    long sy;
    long curx;
    long cury;
    long ctlx;
    long ctly;
    long pend;
    long qx;
    long qy;
    long first;
    long last;
    long n;
    n = 0;
    while (n < npts) {
        px[n] = gox[k] + fdiv(px[n] * scale_k, scale_e);
        py[n] = band_top + fdiv((band_ymax - py[n]) * scale_k, scale_e);
        n++;
    }
    nedge = 0;
    s = 0;
    c = 0;
    while (c < ncont) {
        e = endp[c];
        if (pon[s]) {
            sx = px[s];
            sy = py[s];
            first = s + 1;
            last = e;
        } else if (pon[e]) {
            sx = px[e];
            sy = py[e];
            first = s;
            last = e - 1;
        } else {
            sx = fdiv(px[s] + px[e], 2);
            sy = fdiv(py[s] + py[e], 2);
            first = s;
            last = e;
        }
        curx = sx;
        cury = sy;
        pend = 0;
        ctlx = 0;
        ctly = 0;
        i = first;
        while (i <= last) {
            qx = px[i];
            qy = py[i];
            if (pon[i]) {
                if (pend) {
                    if (!add_quad(curx, cury, ctlx, ctly, qx, qy)) return 0;
                } else {
                    if (!add_edge(curx, cury, qx, qy)) return 0;
                }
                curx = qx;
                cury = qy;
                pend = 0;
            } else {
                if (pend) {
                    sx = fdiv(ctlx + qx, 2);
                    sy = fdiv(ctly + qy, 2);
                    if (!add_quad(curx, cury, ctlx, ctly, sx, sy)) return 0;
                    curx = sx;
                    cury = sy;
                    /* the contour's start is kept apart below */
                }
                ctlx = qx;
                ctly = qy;
                pend = 1;
            }
            i++;
        }
        /* close back to the contour's start point */
        if (pon[s]) {
            sx = px[s];
            sy = py[s];
        } else if (pon[e]) {
            sx = px[e];
            sy = py[e];
        } else {
            sx = fdiv(px[s] + px[e], 2);
            sy = fdiv(py[s] + py[e], 2);
        }
        if (pend) {
            if (!add_quad(curx, cury, ctlx, ctly, sx, sy)) return 0;
        } else {
            if (!add_edge(curx, cury, sx, sy)) return 0;
        }
        s = e + 1;
        c++;
    }
    return 1;
}

/* fill by the nonzero rule at pixel centers; ink box into ink[4k..4k+3]; 0 if no ink */
long fill(long k)
{
    char *pic;
    long r;
    long c;
    long i;
    long yc;
    long xc;
    long ya;
    long yb;
    long xa;
    long xb;
    long d;
    long w;
    long at;
    long any;
    pic = pics + 30015 * k;
    at = put(pic, 0, 30015, "P6\n100 100\n255\n");
    i = 0;
    while (i < 10000) {
        pic[at + 3 * i] = 15;
        pic[at + 3 * i + 1] = 23;
        pic[at + 3 * i + 2] = 42;
        i++;
    }
    ink[4 * k] = 100;
    ink[4 * k + 1] = 100;
    ink[4 * k + 2] = -1;
    ink[4 * k + 3] = -1;
    any = 0;
    r = 0;
    while (r < 100) {
        yc = 256 * r + 128;
        ncr = 0;
        i = 0;
        while (i < nedge) {
            if (ey0[i] < ey1[i]) {
                ya = ey0[i];
                xa = ex0[i];
                yb = ey1[i];
                xb = ex1[i];
                d = 1;
            } else {
                ya = ey1[i];
                xa = ex1[i];
                yb = ey0[i];
                xb = ex0[i];
                d = -1;
            }
            if (yc >= ya && yc < yb) {
                if (ncr >= 2048) return -1;
                crx[ncr] = xa + fdiv((yc - ya) * (xb - xa), yb - ya);
                crd[ncr] = d;
                ncr++;
            }
            i++;
        }
        c = 0;
        while (c < 100) {
            xc = 256 * c + 128;
            w = 0;
            i = 0;
            while (i < ncr) {
                if (crx[i] < xc) w = w + crd[i];
                i++;
            }
            if (w != 0) {
                pic[at + 3 * (100 * r + c)] = 248;
                pic[at + 3 * (100 * r + c) + 1] = 250;
                pic[at + 3 * (100 * r + c) + 2] = 252;
                any = 1;
                if (c < ink[4 * k]) ink[4 * k] = c;
                if (r < ink[4 * k + 1]) ink[4 * k + 1] = r;
                if (c > ink[4 * k + 2]) ink[4 * k + 2] = c;
                if (r > ink[4 * k + 3]) ink[4 * k + 3] = r;
            }
            c++;
        }
        r++;
    }
    return any;
}

char *word_of(long k)
{
    if (k == 0) return "zero";
    if (k == 1) return "one";
    if (k == 2) return "two";
    if (k == 3) return "three";
    if (k == 4) return "four";
    if (k == 5) return "five";
    if (k == 6) return "six";
    if (k == 7) return "seven";
    if (k == 8) return "eight";
    if (k == 9) return "nine";
    if (k == 10) return "equals";
    if (k == 11) return "plus";
    if (k == 12) return "minus";
    if (k == 13) return "times";
    if (k == 14) return "divide";
    return "question";
}

char *context_of(long k)
{
    if (k < 10) return "counting things; the numbers on the math cards";
    if (k == 10) return "on the math cards, between a question and its answer";
    if (k == 11) return "on the add cards, between the two numbers";
    if (k == 12) return "on the subtract cards, between the two numbers; in front of a negative answer";
    if (k == 13) return "on the multiply cards, between the two numbers";
    if (k == 14) return "on the divide cards, between the two numbers";
    return "on the question cards, where the answer goes";
}

char *meaning_of(long k)
{
    if (k == 10) return "the equals sign: the two sides are the same amount";
    if (k == 11) return "the plus sign: put the two amounts together";
    if (k == 12) return "the minus sign: take the second amount away; in front of a number it means below zero";
    if (k == 13) return "the times sign: that many groups of the first amount";
    if (k == 14) return "the divide sign: share the first amount into that many equal parts";
    return "the question mark: the answer is not shown yet";
}

void hexout(char *dst)
{
    char *alpha;
    long j;
    long b;
    alpha = "0123456789abcdef";
    j = 0;
    while (j < 32) {
        b = digest[j] & 255;
        dst[2 * j] = alpha[b / 16];
        dst[2 * j + 1] = alpha[b % 16];
        j++;
    }
    dst[64] = 0;
}

void man_line(char *buf, long n, char *name)
{
    char hex[65];
    kct_sha256(buf, n, digest);
    hexout(hex);
    mlen = put(man, mlen, 8192, hex);
    mlen = put(man, mlen, 8192, "  ");
    mlen = put(man, mlen, 8192, name);
    mlen = put(man, mlen, 8192, "\n");
}

long make_path(char *name)
{
    long n;
    n = put(path, 0, 8192, outdir);
    if (n > 0 && path[n - 1] != 47) n = put(path, n, 8192, "/");
    n = put(path, n, 8192, name);
    return n < 8000;
}

long save(char *name, char *buf, long n)
{
    long fd;
    long k;
    long ok;
    if (!make_path(name)) return 0;
    fd = sys_open(path, 577, 420);
    if (fd < 0) return 0;
    ok = 1;
    while (n > 0 && ok) {
        k = sys_write(fd, buf, n);
        if (k <= 0) ok = 0;
        else {
            buf = buf + k;
            n = n - k;
        }
    }
    if (sys_close(fd) < 0) return 0;
    return ok;
}

int main(void)
{
    struct kct_obj arg;
    long fd;
    long got;
    long k;
    long r;
    long maxadv;
    long ymin;
    long ymax;
    long ext;
    char one[2];
    char name[64];
    if (kct_argc() != 3) return 2;
    arg.base = fontpath;
    arg.cap = 4096;
    if (kct_arg(1, &arg) <= 0 || fontpath[0] != 47) return 2;
    arg.base = outdir;
    arg.cap = 4000;
    if (kct_arg(2, &arg) <= 0 || outdir[0] != 47) return 2;
    put(chars, 0, 17, "0123456789=+-*/?");

    fd = sys_open(fontpath, 0, 0);
    if (fd < 0) return refuse("cannot open the font", 0);
    fsize = 0;
    while (fsize < 1048576) {
        got = sys_read(fd, font + fsize, 1048576 - fsize);
        if (got < 0) {
            sys_close(fd);
            return refuse("cannot read the font", 0);
        }
        if (got == 0) break;
        fsize = fsize + got;
    }
    sys_close(fd);
    if (fsize >= 1048576) return refuse("font over 1,048,575 bytes", 0);
    if (fsize < 12 || u32(0) != 65536) return refuse("not a TrueType outline font (version 1.0)", 0);

    t_head = find_table("head");
    t_hhea = find_table("hhea");
    t_hmtx = find_table("hmtx");
    t_loca = find_table("loca");
    t_glyf = find_table("glyf");
    t_cmap = find_table("cmap");
    t_maxp = find_table("maxp");
    if (t_head < 0 || t_hhea < 0 || t_hmtx < 0 || t_loca < 0 || t_glyf < 0 || t_cmap < 0 || t_maxp < 0)
        return refuse("a needed table is missing (head hhea hmtx loca glyf cmap maxp)", 0);
    if (!has(t_head, 54) || u32(t_head + 12) != 1594834165) return refuse("head table damaged", 0);
    upem = u16(t_head + 18);
    locfmt = s16(t_head + 50);
    if (upem < 16 || (locfmt != 0 && locfmt != 1)) return refuse("head values out of range", 0);
    nhm = u16(t_hhea + 34);
    nglyphs = u16(t_maxp + 4);
    if (nhm < 1 || nhm > nglyphs || !has(t_hmtx, 4 * nhm)) return refuse("hhea or hmtx damaged", 0);
    cmap4 = find_cmap4();
    if (cmap4 < 0) return refuse("no cmap format 4 subtable", 0);

    k = 0;
    while (k < 16) {
        gidx[k] = glyph_of(chars[k]);
        if (gidx[k] <= 0 || gidx[k] >= nglyphs) return refuse("no glyph for", chars[k]);
        if (gidx[k] < nhm) gadv[k] = u16(t_hmtx + 4 * gidx[k]);
        else gadv[k] = u16(t_hmtx + 4 * (nhm - 1));
        r = load_points(gidx[k]);
        if (r == 1) return refuse("composite glyph (only simple glyphs are read) for", chars[k]);
        if (r != 0) return refuse("empty or damaged glyph for", chars[k]);
        r = t_glyf + glyph_at(gidx[k]);
        gxmin[k] = s16(r + 2);
        gymin[k] = s16(r + 4);
        gxmax[k] = s16(r + 6);
        gymax[k] = s16(r + 8);
        k++;
    }
    maxadv = 0;
    ymin = 32767;
    ymax = -32768;
    k = 0;
    while (k < 16) {
        if (gadv[k] > maxadv) maxadv = gadv[k];
        if (gymin[k] < ymin) ymin = gymin[k];
        if (gymax[k] > ymax) ymax = gymax[k];
        k++;
    }
    ext = ymax - ymin;
    if (maxadv > ext) ext = maxadv;
    if (ext <= 0) return refuse("no extent", 0);
    scale_k = 23552;
    scale_e = ext;
    band_ymax = ymax;
    band_top = (25600 - fdiv((ymax - ymin) * scale_k, scale_e)) / 2;

    k = 0;
    while (k < 16) {
        gox[k] = (25600 - fdiv(gadv[k] * scale_k, scale_e)) / 2;
        if (gox[k] < 0) return refuse("advance wider than the picture for", chars[k]);
        if (load_points(gidx[k]) != 0) return refuse("glyph changed between reads for", chars[k]);
        if (!build_edges(k)) return refuse("too many edges for", chars[k]);
        r = fill(k);
        if (r < 0) return refuse("too many crossings for", chars[k]);
        if (r == 0) return refuse("no ink drawn for", chars[k]);
        k++;
    }

    /* ITEMS.xml */
    xlen = 0;
    xml[0] = 0;
    xs("<!-- Lesson items from kct_glyphs: the 16 characters of the math cards, each drawn from DejaVu Sans\n");
    xs("     (kct/school/fonts/DejaVuSans.ttf, its license kct/school/fonts/copyright) as a 100 x 100 picture.\n");
    xs("     The sound files are named and not yet recorded. -->\n<items>\n");
    k = 0;
    while (k < 16) {
        one[0] = chars[k];
        one[1] = 0;
        xs("<item>\n  <class>");
        if (k < 10) xs("1 counting / 1 digits");
        else xs("5 math / 1 marks");
        xs("</class>\n  <name>");
        xs(one);
        xs("</name>\n  <sound>");
        xs(word_of(k));
        xs(".wav</sound>\n  <sight>");
        xs(word_of(k));
        xs(".ppm</sight>\n  <context>");
        xs(context_of(k));
        xs("</context>\n  <description>");
        if (k < 10) {
            xs("the digit ");
            xs(one);
            xs(", ");
            xs(word_of(k));
        } else xs(meaning_of(k));
        xs("; drawn from the DejaVu Sans font</description>\n</item>\n");
        k++;
    }
    xs("</items>\n");
    if (xlen >= 65535) return refuse("ITEMS.xml over its buffer", 0);

    /* BOXES.txt */
    blen = 0;
    boxes[0] = 0;
    bs("BOXES - kct_glyphs. Font units per em ");
    bn(upem);
    bs(". One scale for all 16: E = ");
    bn(scale_e);
    bs(" font units (the larger of the widest advance ");
    bn(maxadv);
    bs(" and the band ");
    bn(ymin);
    bs("..");
    bn(ymax);
    bs(") map to K = ");
    bn(scale_k);
    bs(" sub-pixels (1/256 pixel; 92 pixels).\n");
    bs("Picture x(fu) = ox + floor(fu * K / E) sub-pixels; y(fu) = top + floor((");
    bn(band_ymax);
    bs(" - fu) * K / E) sub-pixels, rows downward; top = ");
    bn(band_top);
    bs(". A pixel is ink when its center is inside (nonzero rule).\n");
    bs("char word glyph advance ox | glyf box xMin yMin xMax yMax (font units) | ink box drawn x0 y0 x1 y1 (pixels, inclusive)\n");
    k = 0;
    while (k < 16) {
        one[0] = chars[k];
        one[1] = 0;
        bs(one);
        bs(" ");
        bs(word_of(k));
        bs(" ");
        bn(gidx[k]);
        bs(" ");
        bn(gadv[k]);
        bs(" ");
        bn(gox[k]);
        bs(" | ");
        bn(gxmin[k]);
        bs(" ");
        bn(gymin[k]);
        bs(" ");
        bn(gxmax[k]);
        bs(" ");
        bn(gymax[k]);
        bs(" | ");
        bn(ink[4 * k]);
        bs(" ");
        bn(ink[4 * k + 1]);
        bs(" ");
        bn(ink[4 * k + 2]);
        bs(" ");
        bn(ink[4 * k + 3]);
        bs("\n");
        k++;
    }
    if (blen >= 16383) return refuse("BOXES.txt over its buffer", 0);

    /* MANIFEST.sha256 - ITEMS.xml and the 16 pictures */
    mlen = 0;
    man[0] = 0;
    man_line(xml, xlen, "ITEMS.xml");
    k = 0;
    while (k < 16) {
        put(name, put(name, 0, 64, word_of(k)), 64, ".ppm");
        man_line(pics + 30015 * k, 30015, name);
        k++;
    }

    k = 0;
    while (k < 16) {
        put(name, put(name, 0, 64, word_of(k)), 64, ".ppm");
        if (!save(name, pics + 30015 * k, 30015)) return refuse("cannot write a picture", chars[k]);
        k++;
    }
    if (!save("ITEMS.xml", xml, xlen)) return refuse("cannot write ITEMS.xml", 0);
    if (!save("BOXES.txt", boxes, blen)) return refuse("cannot write BOXES.txt", 0);
    if (!save("MANIFEST.sha256", man, mlen)) return refuse("cannot write MANIFEST.sha256", 0);
    say("kct_glyphs: 16 pictures, ITEMS.xml, BOXES.txt, MANIFEST.sha256 written\n");
    return 0;
}
