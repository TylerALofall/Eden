/* organcheck.c - KCT port of SECTION-N/organcheck.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (static const array, stdio.h, for/++).
 * Ported to KCT C99: zero standard headers, zero heap, zero float.
 */
long sys_write(long fd, char *buf, long n);

long organ[16];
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
void out_u3(unsigned long v) {
    if (v < 10) out_s("  ");
    else if (v < 100) out_s(" ");
    out_u(v);
}
void init_organs(void) {
    organ[0] = 1; organ[1] = 2; organ[2] = 3; organ[3] = 5;
    organ[4] = 7; organ[5] = 6; organ[6] = 10; organ[7] = 14;
    organ[8] = 15; organ[9] = 21; organ[10] = 30; organ[11] = 35;
    organ[12] = 42; organ[13] = 70; organ[14] = 210; organ[15] = 0;
}

int main(void) {
    unsigned long d;
    long divisors; long matched; long missing; long found; long i;
    init_organs();
    divisors = 0; matched = 0; missing = 0;
    out_s("divisors of 210, and whether Kimi's organ table carries each:\n\n");
    d = 1;
    while (d <= 210) {
        if (210 % d == 0) {
            divisors = divisors + 1;
            found = 0; i = 0;
            while (i < 16) { if (organ[i] == d) found = 1; i = i + 1; }
            if (found) matched = matched + 1; else missing = missing + 1;
            out_s("  "); out_u3(d); out_s("  ");
            if (found) out_s("present\n"); else out_s("*** ABSENT ***\n");
        }
        d = d + 1;
    }
    out_s("\n  210 has "); out_u(divisors); out_s(" divisors; "); out_u(matched);
    out_s(" are present, "); out_u(missing); out_s(" absent\n");
    out_s("  organ slots: 16, of which 1 is SILENCE (period 0)\n");
    out_s("  so the table holds 15 real periods for "); out_u(divisors); out_s(" divisors\n");
    if (missing != 0) return 1;
    return 0;
}
