/* phicheck.c - KCT port of SECTION-N/phicheck.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (stdio.h, const arrays, for/++).
 * Ported to KCT C99: zero standard headers, zero heap, whole numbers only.
 */
long sys_write(long fd, char *buf, long n);

unsigned long womb_p[5];
unsigned long womb_e[5];
unsigned long wheel_p[4];
unsigned long wheel_e[4];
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
void out_u_r4(unsigned long v) {
    if (v < 10) out_s("   "); else if (v < 100) out_s("  "); else if (v < 1000) out_s(" ");
    out_u(v);
}
void out_u_l2(unsigned long v) { out_u(v); if (v < 10) out_s(" "); }
void out_u_l4(unsigned long v) {
    out_u(v);
    if (v < 10) out_s("   "); else if (v < 100) out_s("  "); else if (v < 1000) out_s(" ");
}
long is_fib(unsigned long n, unsigned long *which) {
    unsigned long a; unsigned long b; unsigned long i; unsigned long t;
    a = 1; b = 1; i = 2;
    if (n == 1) { *which = 1; return 1; }
    while (b < n) { t = a + b; a = b; b = t; i = i + 1; }
    *which = i;
    return b == n;
}
void init_tables(void) {
    womb_p[0] = 2; womb_p[1] = 3; womb_p[2] = 5; womb_p[3] = 7; womb_p[4] = 19;
    womb_e[0] = 8; womb_e[1] = 3; womb_e[2] = 2; womb_e[3] = 1; womb_e[4] = 1;
    wheel_p[0] = 2; wheel_p[1] = 3; wheel_p[2] = 5; wheel_p[3] = 7;
    wheel_e[0] = 4; wheel_e[1] = 3; wheel_e[2] = 1; wheel_e[3] = 1;
}

int main(void) {
    unsigned long i; unsigned long w; long womb_all; long wheel_all; long f;
    unsigned long a; unsigned long b; unsigned long t; long k;
    init_tables();
    womb_all = 1; wheel_all = 1;

    out_s("=== the WOMB, 2^8 x 3^3 x 5^2 x 7 x 19 ===\n\n");
    i = 0;
    while (i < 5) {
        f = is_fib(womb_e[i], &w);
        if (!f) womb_all = 0;
        out_s("    prime "); out_u_l2(womb_p[i]); out_s("  exponent "); out_u(womb_e[i]);
        out_s("   Fibonacci? "); if (f) out_s("yes\n"); else out_s("NO\n");
        i = i + 1;
    }
    out_s("\n    every womb exponent is a Fibonacci number: ");
    if (womb_all) out_s("YES\n"); else out_s("no\n");
    out_s("    the exponents in order are  8 3 2 1 1\n");
    out_s("    Fibonacci descending is     8 5 3 2 1 1\n");
    out_s("    the only one skipped is 5 - and 5 appears as a BASE instead.\n");

    out_s("\n=== the WHEEL, 2^4 x 3^3 x 5 x 7 ===\n\n");
    i = 0;
    while (i < 4) {
        f = is_fib(wheel_e[i], &w);
        if (!f) wheel_all = 0;
        out_s("    prime "); out_u_l2(wheel_p[i]); out_s("  exponent "); out_u(wheel_e[i]);
        out_s("   Fibonacci? "); if (f) out_s("yes\n"); else out_s("NO\n");
        i = i + 1;
    }
    out_s("\n    every wheel exponent is a Fibonacci number: ");
    if (wheel_all) out_s("YES\n"); else out_s("no\n");
    out_s("    exponent 4 is NOT Fibonacci. So the pattern holds for the\n");
    out_s("    womb and BREAKS for the wheel. Reported, not smoothed over.\n");

    out_s("\n=== Fibonacci ratios, for scale ===\n\n");
    a = 1; b = 1;
    out_s("    ratio            x1000000 (whole numbers only)\n");
    k = 0;
    while (k < 12) {
        out_s("    "); out_u_r4(b); out_s(" / "); out_u_l4(a); out_s("      ");
        out_u((b * 1000000) / a); out_s("\n");
        t = a + b; a = b; b = t;
        k = k + 1;
    }
    out_s("\n    phi x 1000000 is about 1618034. The ratios climb to it.\n");
    return 0;
}
