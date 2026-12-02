/* womb.c - KCT port of SECTION-N/womb.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (stdio.h, for/++).
 * Ported to KCT C99: zero standard headers, zero heap, whole numbers only.
 */
long sys_write(long fd, char *buf, long n);

#define TET_WHEEL       15120
#define TET_WOMB     22982400
#define TET_SLICE_GRID 302400
#define TET_PYTHAGOREAN   432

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
unsigned long ipow(unsigned long b, unsigned long e) {
    unsigned long v; unsigned long i;
    v = 1; i = 0;
    while (i < e) { v = v * b; i = i + 1; }
    return v;
}

int main(void) {
    unsigned long n; unsigned long d; unsigned long divisors;
    unsigned long best_lo; unsigned long best_hi;
    divisors = 0; best_lo = 0; best_hi = 0;
    n = ipow(2, 8) * ipow(3, 3) * ipow(5, 2) * 7 * 19;

    out_s("=== 2^8 x 3^3 x 5^2 x 7 x 19 ===\n\n");
    out_s("    = "); out_u(n); out_s("\n");
    out_s("    TET_WOMB in the locked tet.h = "); out_u(TET_WOMB); out_s("\n");
    out_s("    SAME NUMBER: "); if (n == TET_WOMB) out_s("YES\n\n"); else out_s("NO\n\n");

    out_s("=== where it comes from ===\n\n");
    out_s("    seconds in a day        86400 = 2^7 x 3^3 x 5^2\n");
    out_s("    gestation days            266 = 2 x 7 x 19\n");
    out_s("    86400 x 266             = "); out_u(86400 * 266);
    if (86400 * 266 == n) out_s("   = the womb\n"); else out_s("   MISMATCH\n");
    out_s("    266 days as weeks         266 / 7 = "); out_u(266 / 7); out_s(" weeks exactly\n");
    out_s("    so 19 enters through the gestation, not through the wheel.\n");
    out_s("    the wheel's primes are 2 3 5 7. The womb adds ONE new prime: 19.\n\n");

    out_s("=== how it tiles ===\n\n");
    out_s("    womb / wheel        = "); out_u(n / TET_WHEEL);
    out_s("  remainder "); out_u(n % TET_WHEEL); out_s("\n");
    out_s("    slice grid / wheel  = "); out_u(TET_SLICE_GRID / TET_WHEEL);
    out_s("  remainder "); out_u(TET_SLICE_GRID % TET_WHEEL); out_s("\n");
    out_s("    tet.h claims 1520 and 20. agree: ");
    if (n / TET_WHEEL == 1520 && TET_SLICE_GRID / TET_WHEEL == 20) out_s("YES\n\n"); else out_s("NO\n\n");

    out_s("=== how many cells does the womb lattice have ===\n\n");
    out_s("    exponents        8   3   2   1   1\n");
    out_s("    exponent+1       9 x 4 x 3 x 2 x 2 = "); out_u(9 * 4 * 3 * 2 * 2); out_s("\n");
    d = 1;
    while (d <= n) {
        if (d * d > n) break;
        if (n % d == 0) { divisors = divisors + 2; best_lo = d; }
        d = d + 1;
    }
    if (best_lo * best_lo == n) divisors = divisors - 1;
    best_hi = n / best_lo;
    out_s("    counted by division: "); out_u(divisors); out_s(" divisors\n");
    out_s("    TET_PYTHAGOREAN in tet.h = "); out_u(TET_PYTHAGOREAN); out_s("\n");
    out_s("    the womb has exactly as many divisors as the Pythagorean\n");
    out_s("    half of the wheel is large: ");
    if (divisors == TET_PYTHAGOREAN) out_s("YES\n\n"); else out_s("NO\n\n");

    out_s("=== the mirror axis of the womb ===\n\n");
    out_s("    innermost divisor pair: "); out_u(best_lo); out_s(" x "); out_u(best_hi);
    out_s(" = "); out_u(best_lo * best_hi); out_s("\n");
    out_s("    they differ by "); out_u(best_hi - best_lo); out_s("\n");
    out_s("    "); out_u(best_hi); out_s(" = 2^6 x 3 x 5^2      ");
    out_u(best_lo); out_s(" = 2^2 x 3^2 x 7 x 19\n");
    out_s("    one side carries the day, the other carries the gestation.\n");
    return 0;
}
