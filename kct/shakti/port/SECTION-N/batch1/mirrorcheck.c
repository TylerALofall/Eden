/* mirrorcheck.c - KCT port of SECTION-N/mirrorcheck.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (static const arrays, stdio.h, for/++).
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
    if (v < 10) out_s("  "); else if (v < 100) out_s(" ");
    out_u(v);
}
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
void out_pad7(char *s) {
    long n; long i;
    out_s(s);
    n = slen(s);
    i = n; while (i < 7) { out_s(" "); i = i + 1; }
}
void init_organs(void) {
    organ[0] = 1; organ[1] = 2; organ[2] = 3; organ[3] = 5;
    organ[4] = 7; organ[5] = 6; organ[6] = 10; organ[7] = 14;
    organ[8] = 15; organ[9] = 21; organ[10] = 30; organ[11] = 35;
    organ[12] = 42; organ[13] = 70; organ[14] = 210; organ[15] = 0;
}
long slot_of(unsigned long p) {
    long i; i = 0;
    while (i < 16) { if (organ[i] == p) return i; i = i + 1; }
    return -1;
}

int main(void) {
    long i; long broken; unsigned long p; unsigned long partner; long at;
    init_organs();
    broken = 0;
    out_s("organ x partner == 210, the mirror law on the organ wheel:\n\n");
    i = 0;
    while (i < 15) {
        p = organ[i];
        if (p != 0) {
            if (210 % p != 0) {
                out_s("  "); out_s(organ_name(i)); out_s(" does not divide 210\n");
            } else {
                partner = 210 / p;
                at = slot_of(partner);
                if (at >= 0) {
                    out_s("  "); out_pad7(organ_name(i)); out_s(" "); out_u3(p);
                    out_s("  x  "); out_pad7(organ_name(at)); out_s(" "); out_u3(partner); out_s("  = 210\n");
                } else {
                    out_s("  "); out_pad7(organ_name(i)); out_s(" "); out_u3(p);
                    out_s("  x  (none) "); out_u3(partner); out_s("  = 210   *** PARTNER MISSING ***\n");
                    broken = broken + 1;
                }
            }
        }
        i = i + 1;
    }
    out_s("\n  organs whose mirror partner is absent: "); out_u(broken); out_s("\n");
    if (broken != 0) return 1;
    return 0;
}
