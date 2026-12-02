/* mirroraxis.c - KCT port of SECTION-N/mirroraxis.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (static const arrays, stdio.h, for/++).
 * Ported to KCT C99: zero standard headers, zero heap, zero float.
 */
long sys_write(long fd, char *buf, long n);

long organ[15];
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
void out_u4(unsigned long v) {
    if (v < 10) out_s("   "); else if (v < 100) out_s("  "); else if (v < 1000) out_s(" ");
    out_u(v);
}
void out_pad8(char *s) {
    long n; long i; out_s(s); n = slen(s);
    i = n; while (i < 8) { out_s(" "); i = i + 1; }
}
void init_organs(void) {
    organ[0] = 1; organ[1] = 2; organ[2] = 3; organ[3] = 5; organ[4] = 7;
    organ[5] = 6; organ[6] = 10; organ[7] = 14; organ[8] = 15; organ[9] = 21;
    organ[10] = 30; organ[11] = 35; organ[12] = 42; organ[13] = 70; organ[14] = 210;
}
char *organ_name(long idx) {
    if (idx == 0) return "heart";   if (idx == 1) return "eyes";
    if (idx == 2) return "ears";    if (idx == 3) return "hands";
    if (idx == 4) return "voice";   if (idx == 5) return "mind";
    if (idx == 6) return "soul";    if (idx == 7) return "body";
    if (idx == 8) return "self";    if (idx == 9) return "spirit";
    if (idx == 10) return "flesh";  if (idx == 11) return "breath";
    if (idx == 12) return "blood";  if (idx == 13) return "bone";
    return "all";
}
char *name_of(unsigned long p) {
    long i; i = 0;
    while (i < 15) { if (organ[i] == p) return organ_name(i); i = i + 1; }
    return "(absent)";
}

int main(void) {
    unsigned long p; unsigned long q; long consecutive; char *np; char *nq;
    init_organs();
    consecutive = 0;
    out_s("=== every pair of consecutive integers whose product is 210 ===\n\n");
    p = 1;
    while (p * (p + 1) <= 210) {
        if (p * (p + 1) == 210) {
            out_s("    "); out_u(p); out_s(" x "); out_u(p + 1); out_s(" = 210     -> ");
            out_s(name_of(p)); out_s(" x "); out_s(name_of(p + 1)); out_s("\n");
            consecutive = consecutive + 1;
        }
        p = p + 1;
    }
    out_s("\n    consecutive pairs found: "); out_u(consecutive); out_s("\n");
    out_s("    That pair straddles the mirror axis: nothing sits closer to\n");
    out_s("    the centre, because no integer squares to 210.\n");

    out_s("\n=== the pairs, ordered outward from the axis ===\n\n");
    out_s("    inner               outer         \n");
    p = 14;
    while (p >= 1) {
        if (210 % p == 0) {
            q = 210 / p;
            np = name_of(p); nq = name_of(q);
            out_s("    "); out_pad8(np); out_s(" "); out_u4(p);
            out_s("  x  "); out_pad8(nq); out_s(" "); out_u4(q); out_s("  = 210");
            if (np[0] == 40 || nq[0] == 40) out_s("   *** one side missing ***");
            out_s("\n");
        }
        p = p - 1;
    }
    out_s("\n    heart is period 1: the outermost point of the mirror.\n");
    out_s("    Its partner is all, period 210 - the whole wheel.\n");
    out_s("    heart x all = 210. The reflection is anchored ON the heart.\n");
    return 0;
}
