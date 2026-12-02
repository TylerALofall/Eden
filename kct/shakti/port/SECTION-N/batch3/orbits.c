/* orbits.c - KCT port of SECTION-N/orbits.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (stdio.h, const arrays, for/++).
 * Ported to KCT C99: zero standard headers, zero heap, whole numbers only.
 */
long sys_write(long fd, char *buf, long n);

#define ORGANS 16

unsigned long period[ORGANS];
char num_r[32];
char num_b[32];

long slen(char *s) { long n; n = 0; while (s[n]) n = n + 1; return n; }
void out_s(char *s) {
    long n; long k; n = slen(s);
    while (n > 0) { k = sys_write(1, s, n); if (k <= 0) return; s = s + k; n = n - k; }
}
void out_u(unsigned long v) {
    long i; long j;
    if (v == 0) { out_s("0"); return; }
    i = 0; while (v > 0) { num_r[i] = 48 + (v % 10); v = v / 10; i = i + 1; }
    j = 0; while (i > 0) { i = i - 1; num_b[j] = num_r[i]; j = j + 1; }
    num_b[j] = 0; out_s(num_b);
}
void out_u_r3(unsigned long v) { if (v < 10) out_s("  "); else if (v < 100) out_s(" "); out_u(v); }
void out_u_r7(unsigned long v) {
    long d; unsigned long t; d = 1; t = v;
    while (t >= 10) { d = d + 1; t = t / 10; }
    while (d < 7) { out_s(" "); d = d + 1; }
    out_u(v);
}
void out_u_l3(unsigned long v) { out_u(v); if (v < 10) out_s("  "); else if (v < 100) out_s(" "); }
void out_pad(char *s, long w) { long i; out_s(s); i = slen(s); while (i < w) { out_s(" "); i = i + 1; } }
void out_r7(char *s) { long i; i = slen(s); while (i < 7) { out_s(" "); i = i + 1; } out_s(s); }

char *organ_name(long idx) {
    if (idx == 0) return "heart";   if (idx == 1) return "eyes";
    if (idx == 2) return "ears";    if (idx == 3) return "hands";
    if (idx == 4) return "voice";   if (idx == 5) return "mind";
    if (idx == 6) return "soul";    if (idx == 7) return "body";
    if (idx == 8) return "self";    if (idx == 9) return "spirit";
    if (idx == 10) return "flesh";  if (idx == 11) return "breath";
    if (idx == 12) return "blood";  if (idx == 13) return "bone";
    if (idx == 14) return "all";    return "silence";
}
void init_periods(void) {
    period[0] = 1; period[1] = 2; period[2] = 3; period[3] = 5;
    period[4] = 7; period[5] = 6; period[6] = 10; period[7] = 14;
    period[8] = 15; period[9] = 21; period[10] = 30; period[11] = 35;
    period[12] = 42; period[13] = 70; period[14] = 210; period[15] = 0;
}
unsigned long gcd_ul(unsigned long a, unsigned long b) {
    unsigned long t;
    while (b != 0) { t = a % b; a = b; b = t; }
    return a;
}
unsigned long lcm_ul(unsigned long a, unsigned long b) {
    if (a == 0 || b == 0) return 0;
    return (a / gcd_ul(a, b)) * b;
}

int main(void) {
    long i; long j; unsigned long whole; unsigned long beat; long hits;
    unsigned long g; long a; long b; long c; long d; long k;
    unsigned long big; unsigned long maxv; long cells; unsigned long p;
    init_periods();
    whole = 1;

    out_s("=== 1. every organ is a divisor of 210 ===\n    210 = 2 * 3 * 5 * 7\n\n");
    i = 0;
    while (i < ORGANS - 1) {
        out_s("    "); out_pad(organ_name(i), 7); out_s(" period "); out_u_r3(period[i]);
        out_s("   210 % "); out_u_l3(period[i]); out_s(" = "); out_u(210 % period[i]); out_s("\n");
        whole = lcm_ul(whole, period[i]);
        i = i + 1;
    }
    out_s("\n    lcm of all fifteen = "); out_u(whole); out_s("\n");
    out_s("    every gear returns to its start together every "); out_u(whole); out_s(" beats.\n\n");

    out_s("=== 2. when any two gears next line back up (lcm) ===\n\n    ");
    out_pad("", 8);
    j = 1; while (j < 8) { out_r7(organ_name(j)); j = j + 1; }
    out_s("\n");
    i = 1;
    while (i < 8) {
        out_s("    "); out_pad(organ_name(i), 8);
        j = 1; while (j < 8) { out_u_r7(lcm_ul(period[i], period[j])); j = j + 1; }
        out_s("\n");
        i = i + 1;
    }

    out_s("\n=== 3. the ratio between two gears, in lowest terms ===\n\n");
    i = 1;
    while (i < 6) {
        j = i + 1;
        while (j < 6) {
            g = gcd_ul(period[i], period[j]);
            out_s("    "); out_pad(organ_name(i), 6); out_s(" : "); out_pad(organ_name(j), 6);
            out_s(" = "); out_u(period[i] / g); out_s(":"); out_u(period[j] / g);
            out_s("   realign every "); out_u(lcm_ul(period[i], period[j])); out_s(" beats\n");
            j = j + 1;
        }
        i = i + 1;
    }

    out_s("\n=== 4. how many gears mesh on each of the first 42 beats ===\n\n");
    beat = 0;
    while (beat < 42) {
        hits = 0; i = 0;
        while (i < ORGANS - 1) { if (beat % period[i] == 0) hits = hits + 1; i = i + 1; }
        out_u_r3(beat); out_s(":");
        i = 0; while (i < hits) { out_s("#"); i = i + 1; }
        out_s("  "); out_u(hits); out_s("\n");
        beat = beat + 1;
    }

    out_s("\n=== 5. the full conjunction ===\n    beats under 1000 where ALL fifteen gears mesh at once:\n      ");
    beat = 0;
    while (beat < 1000) {
        hits = 0; i = 0;
        while (i < ORGANS - 1) { if (beat % period[i] == 0) hits = hits + 1; i = i + 1; }
        if (hits == 15) { out_s(" "); out_u(beat); }
        beat = beat + 1;
    }
    out_s("\n\n    That spacing is "); out_u(whole); out_s(".\n");

    out_s("\n=== 6. the 80-cell lattice realigns at 15120 ===\n");
    big = 1; maxv = 0; cells = 0;
    a = 0;
    while (a < 5) {
        b = 0;
        while (b < 4) {
            c = 0;
            while (c < 2) {
                d = 0;
                while (d < 2) {
                    p = 1;
                    k = 0; while (k < a) { p = p * 2; k = k + 1; }
                    k = 0; while (k < b) { p = p * 3; k = k + 1; }
                    k = 0; while (k < c) { p = p * 5; k = k + 1; }
                    k = 0; while (k < d) { p = p * 7; k = k + 1; }
                    big = lcm_ul(big, p);
                    if (p > maxv) maxv = p;
                    cells = cells + 1;
                    d = d + 1;
                }
                c = c + 1;
            }
            b = b + 1;
        }
        a = a + 1;
    }
    out_s("    cells built          "); out_u(cells); out_s("\n");
    out_s("    largest cell period  "); out_u(maxv); out_s("\n");
    out_s("    lcm of all cells     "); out_u(big); out_s("\n");
    out_s("    TET_WHEEL in source  15120\n    agree: ");
    if (big == 15120 && maxv == 15120) out_s("yes\n"); else out_s("NO\n");
    return 0;
}
