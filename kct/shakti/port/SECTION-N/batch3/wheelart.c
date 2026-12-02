/* wheelart.c - KCT port of SECTION-N/wheelart.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at error 64 (math.h, stdio.h, decimal sin/cos).
 * Ported to KCT C99: whole-number Q14 Bhaskara integer trig for SVG coords, flags 193, zero heap.
 */
long sys_open(char *path, long flags, long mode);
long sys_write(long fd, char *buf, long n);
long sys_close(long fd);

#define E2 5
#define E3 4
#define E5 2
#define E7 2
#define CELLS 80
#define WHEEL 15120

unsigned long tetp[CELLS];
long mirror_idx[CELLS];
unsigned long organ[15];
char num_r[32];
char num_b[32];
long sfd;

long slen(char *s) { long n; n = 0; while (s[n]) n = n + 1; return n; }
void wall(long fd, char *p, long n) { long k; while (n > 0) { k = sys_write(fd, p, n); if (k <= 0) return; p = p + k; n = n - k; } }
void out_s(char *s) { wall(1, s, slen(s)); }
void svg_s(char *s) { wall(sfd, s, slen(s)); }
void fmt_l(long v, char *d) {
    long i; long j; long neg;
    neg = 0; if (v < 0) { neg = 1; v = 0 - v; }
    if (v == 0) { d[0] = 48; d[1] = 0; return; }
    i = 0; while (v > 0) { num_r[i] = 48 + (v % 10); v = v / 10; i = i + 1; }
    j = 0; if (neg) { d[0] = 45; j = 1; }
    while (i > 0) { i = i - 1; d[j] = num_r[i]; j = j + 1; }
    d[j] = 0;
}
void out_u(unsigned long v) { fmt_l(v, num_b); out_s(num_b); }
void svg_l(long v) { fmt_l(v, num_b); svg_s(num_b); }

/* Whole-number Bhaskara sine in tenths-of-degree or integer millicircles (0..36000 = 360.00 deg).
 * Returns sin(deg_x100) * 10000 in [-10000..10000] using pure integer arithmetic. */
long isin_10k(long deg100) {
    long d; long sgn; long x; long num; long den;
    d = deg100 % 36000;
    if (d < 0) d = d + 36000;
    sgn = 1;
    if (d >= 18000) { sgn = -1; d = d - 18000; }
    x = d / 100; /* 0..180 degrees */
    num = 4 * x * (180 - x) * 10000;
    den = 40500 - x * (180 - x);
    return sgn * (num / den);
}
long icos_10k(long deg100) { return isin_10k(deg100 + 9000); }

unsigned long period_of(long a, long b, long c, long d) {
    unsigned long p; long k; p = 1;
    k = 0; while (k < a) { p = p * 2; k = k + 1; }
    k = 0; while (k < b) { p = p * 3; k = k + 1; }
    k = 0; while (k < c) { p = p * 5; k = k + 1; }
    k = 0; while (k < d) { p = p * 7; k = k + 1; }
    return p;
}
long index_of(long a, long b, long c, long d) { return ((a * E3 + b) * E5 + c) * E7 + d; }

void init_organs(void) {
    organ[0] = 1; organ[1] = 2; organ[2] = 3; organ[3] = 5; organ[4] = 7;
    organ[5] = 6; organ[6] = 10; organ[7] = 14; organ[8] = 15; organ[9] = 21;
    organ[10] = 30; organ[11] = 35; organ[12] = 42; organ[13] = 70; organ[14] = 210;
}
char *panel_lbl(long p) {
    if (p == 0) return "80 cells, k=2 : cardioid";
    if (p == 1) return "210 wheel, k=2 : cardioid";
    return "80 cells, k=3 : nephroid";
}
char *panel_col(long p) {
    if (p == 0) return "#ffd75e";
    if (p == 1) return "#7ec8ff";
    return "#9ee49e";
}

int main(void) {
    long a; long b; long c; long d; long i0; long im; long i1; long i;
    long fail_reflect; long fail_product; long fail_mul2; long found;
    long panel; long cx; long cy; long r; long n; long k; long t; long u;
    long deg0; long deg1; long x0; long y0; long x1; long y1;

    fail_reflect = 0; fail_product = 0; fail_mul2 = 0;
    a = 0;
    while (a < E2) {
        b = 0;
        while (b < E3) {
            c = 0;
            while (c < E5) {
                d = 0;
                while (d < E7) {
                    i0 = index_of(a, b, c, d);
                    im = index_of(E2 - 1 - a, E3 - 1 - b, E5 - 1 - c, E7 - 1 - d);
                    tetp[i0] = period_of(a, b, c, d);
                    mirror_idx[i0] = im;
                    if (im != (CELLS - 1) - i0) fail_reflect = fail_reflect + 1;
                    d = d + 1;
                }
                c = c + 1;
            }
            b = b + 1;
        }
        a = a + 1;
    }
    i = 0;
    while (i < CELLS) { if (tetp[i] * tetp[mirror_idx[i]] != WHEEL) fail_product = fail_product + 1; i = i + 1; }

    a = 0;
    while (a < E2 - 1) {
        b = 0;
        while (b < E3) {
            c = 0;
            while (c < E5) {
                d = 0;
                while (d < E7) {
                    i0 = index_of(a, b, c, d);
                    i1 = index_of(a + 1, b, c, d);
                    if (i1 != i0 + 16 || tetp[i1] != tetp[i0] * 2) fail_mul2 = fail_mul2 + 1;
                    d = d + 1;
                }
                c = c + 1;
            }
            b = b + 1;
        }
        a = a + 1;
    }

    out_s("=== the mirror law, checked three ways ===\n\n");
    out_s("  mirror index == 79 - index, all 80 cells    "); if (fail_reflect == 0) out_s("PASS\n"); else out_s("FAIL\n");
    out_s("  cell x mirror == 15120, all 80 cells        "); if (fail_product == 0) out_s("PASS\n"); else out_s("FAIL\n");
    out_s("  doubling a cell moves the index by +16      "); if (fail_mul2 == 0) out_s("PASS\n"); else out_s("FAIL\n");

    init_organs();
    out_s("\n=== the 210 organ wheel ===\n\n  eyes (period 2). Its mirror is 105.\n  is 105 in the organ table? ");
    found = 0; i = 0; while (i < 15) { if (organ[i] == 105) found = 1; i = i + 1; }
    if (found) out_s("yes\n"); else out_s("NO\n");

    sfd = sys_open("wheel_cardioid.svg", 193, 420);
    if (sfd < 0) { out_s("\ncould not write wheel_cardioid.svg (exists or bad path)\n"); return 1; }
    svg_s("<svg viewBox=\"0 0 900 460\" width=\"900\" height=\"460\">\n<rect width=\"900\" height=\"460\" fill=\"#000\"/>\n");
    panel = 0;
    while (panel < 3) {
        cx = 150 + 300 * panel; cy = 210; r = 130;
        if (panel == 1) n = 210; else n = 80;
        if (panel == 2) k = 3; else k = 2;
        svg_s("<circle cx=\""); svg_l(cx); svg_s("\" cy=\""); svg_l(cy); svg_s("\" r=\""); svg_l(r);
        svg_s("\" fill=\"none\" stroke=\"#333\" stroke-width=\"1\"/>\n");
        svg_s("<g stroke=\""); svg_s(panel_col(panel)); svg_s("\" stroke-width=\"0.5\" stroke-opacity=\"0.75\" fill=\"none\">\n");
        t = 0;
        while (t < n) {
            u = (k * t) % n;
            deg0 = (36000 * t) / n;
            deg1 = (36000 * u) / n;
            x0 = cx + (r * icos_10k(deg0)) / 10000;
            y0 = cy + (r * isin_10k(deg0)) / 10000;
            x1 = cx + (r * icos_10k(deg1)) / 10000;
            y1 = cy + (r * isin_10k(deg1)) / 10000;
            svg_s("<line x1=\""); svg_l(x0); svg_s("\" y1=\""); svg_l(y0);
            svg_s("\" x2=\""); svg_l(x1); svg_s("\" y2=\""); svg_l(y1); svg_s("\"/>\n");
            t = t + 1;
        }
        svg_s("</g>\n<text x=\""); svg_l(cx); svg_s("\" y=\"400\" fill=\"#bbb\" font-family=\"monospace\" font-size=\"14\" text-anchor=\"middle\">");
        svg_s(panel_lbl(panel)); svg_s("</text>\n");
        panel = panel + 1;
    }
    svg_s("</svg>\n");
    sys_close(sfd);
    out_s("\n  wrote wheel_cardioid.svg\n");
    if (fail_reflect + fail_product + fail_mul2 != 0) return 1;
    return 0;
}
