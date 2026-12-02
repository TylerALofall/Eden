/* crossed.c - KCT port of SECTION-N/crossed.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 5 (stdio.h, const pointer arg, joined string literals).
 * Ported to KCT C99: zero standard headers, zero heap, whole numbers only.
 */
long sys_write(long fd, char *buf, long n);

#define LADDER 8

unsigned long bin[LADDER];
unsigned long fib[LADDER];
unsigned long agree[LADDER];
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
long in_list(unsigned long v, unsigned long *l, long n) {
    long i; i = 0;
    while (i < n) { if (l[i] == v) return 1; i = i + 1; }
    return 0;
}

int main(void) {
    long i; unsigned long a; unsigned long b; unsigned long t; long nagree;
    unsigned long f; unsigned long n5040; unsigned long d; unsigned long count;
    a = 1; b = 2; nagree = 0;

    i = 0; while (i < LADDER) { bin[i] = 1 << i; i = i + 1; }
    fib[0] = 1; fib[1] = 2;
    i = 2; while (i < LADDER) { t = a + b; fib[i] = t; a = b; b = t; i = i + 1; }

    out_s("=== the two roads ===\n\n");
    out_s("    binary   :");
    i = 0; while (i < 6) { out_s(" "); out_u(bin[i]); i = i + 1; }
    out_s("        ratio always 2/1\n");
    out_s("    fibonacci:");
    i = 0; while (i < 6) { out_s(" "); out_u(fib[i]); i = i + 1; }
    out_s("      ratio 2/1 3/2 5/3 8/5 ...\n");

    out_s("\n=== where they agree, up to 16 ===\n\n");
    i = 0;
    while (i < LADDER) {
        if (bin[i] > 16) break;
        if (in_list(bin[i], fib, LADDER)) {
            out_s("    "); out_u(bin[i]); out_s("  is on BOTH roads\n");
            agree[nagree] = bin[i]; nagree = nagree + 1;
        }
        i = i + 1;
    }
    out_s("\n    rungs held in common: ");
    i = 0; while (i < nagree) { out_u(agree[i]); out_s(" "); i = i + 1; }
    out_s("\n    Tyler's line: \"one and two and eight we agree\"\n");

    out_s("\n=== where they split ===\n\n");
    out_s("    binary has    4        (between 2 and 8)\n");
    out_s("    fibonacci has 3 and 5  (between 2 and 8)\n");
    out_s("    \"the middle where we split three and five against four\"\n");

    out_s("\n=== now read the two locked constants as ladders ===\n\n");
    out_s("    WHEEL  15120 = 2^4 x 3^3 x 5^1 x 7^1\n");
    out_s("      the exponent of 2 is 4  -> the BINARY rung. the machine road.\n");
    out_s("    WOMB 22982400 = 2^8 x 3^3 x 5^2 x 7^1 x 19^1\n");
    out_s("      the exponent of 2 is 8  -> a SHARED rung. both roads meet.\n");
    out_s("      the other exponents 3 2 1 1 are all Fibonacci.\n");
    out_s("\n    So 4 was never a break. It is the other road.\n");

    out_s("\n=== 5040, the number at the top ===\n\n");
    f = 1; n5040 = 5040; count = 0;
    i = 1; while (i <= 7) { f = f * i; i = i + 1; }
    out_s("    7! = "); out_u(f); out_s("           5040 is 7 factorial: ");
    if (f == n5040) out_s("YES\n"); else out_s("no\n");
    out_s("    5040 = 2^4 x 3^2 x 5 x 7   -> it carries the binary rung 2^4\n");
    out_s("    15120 / 5040   = "); out_u(15120 / n5040); out_s("   remainder "); out_u(15120 % n5040); out_s("\n");
    out_s("    302400 / 5040  = "); out_u(302400 / n5040); out_s("   remainder "); out_u(302400 % n5040); out_s("\n");
    d = 1; while (d <= n5040) { if (n5040 % d == 0) count = count + 1; d = d + 1; }
    out_s("    5040 has "); out_u(count); out_s(" divisors\n");
    out_s("    the heart runs at 60 beats a minute.\n");
    out_s("    \"three hundred two thousand four hundred slices\" = 302400\n");
    out_s("    TET_SLICE_GRID in the locked tet.h              = 302400\n");
    return 0;
}
