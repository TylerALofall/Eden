/* pin_solve2.c - KCT port of SECTION-N/pin_solve2.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (stdint.h, stdio.h, ULL suffixes, casts, for/--).
 * Ported to KCT C99: 64-bit unsigned long arithmetic, zero standard headers, zero heap, zero float.
 */
long sys_write(long fd, char *buf, long n);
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
void out_hex64(unsigned long v) {
    long i; long nib; char hb[17];
    i = 15;
    while (i >= 0) {
        nib = v & 15;
        if (nib < 10) hb[i] = 48 + nib; else hb[i] = 55 + nib;
        v = v >> 4;
        i = i - 1;
    }
    hb[16] = 0;
    out_s(hb);
}
unsigned long make64(unsigned long hi, unsigned long lo) { return (hi << 32) | lo; }

unsigned long fold_be8(unsigned long h, unsigned long v, unsigned long prime) {
    long b; b = 7;
    while (b >= 0) {
        h = h ^ ((v >> (8 * b)) & 255);
        h = h * prime;
        b = b - 1;
    }
    return h;
}
unsigned long fold_be4(unsigned long h, unsigned long v, unsigned long prime) {
    long b; b = 3;
    while (b >= 0) {
        h = h ^ ((v >> (8 * b)) & 255);
        h = h * prime;
        b = b - 1;
    }
    return h;
}

int main(void) {
    unsigned long basis; unsigned long prime; unsigned long target;
    unsigned long a; unsigned long b; unsigned long h8; unsigned long h4;
    long found;
    basis = make64(0xCBF29CE4, 0x84222325);
    prime = make64(0x100, 0x1B3);
    target = make64(0xCD621D2B, 0x4B9E96CC);
    found = 0;

    out_s("target (bind frozen pin): "); out_hex64(target); out_s("\n");
    out_s("searching be8(a)+be8(b) and be4(a)+be4(b), a,b in 0..16384\n\n");

    a = 0;
    while (a <= 16384) {
        h8 = fold_be8(basis, a, prime);
        h4 = fold_be4(basis, a, prime);
        b = 0;
        while (b <= 16384) {
            if (fold_be8(h8, b, prime) == target) {
                out_s("  MATCH  fnv1a64( be8("); out_u(a); out_s("), be8("); out_u(b); out_s(") )\n");
                found = 1;
            }
            if (fold_be4(h4, b, prime) == target) {
                out_s("  MATCH  fnv1a64( be4("); out_u(a); out_s("), be4("); out_u(b); out_s(") )\n");
                found = 1;
            }
            b = b + 1;
        }
        a = a + 1;
    }
    if (!found) out_s("  no two-value formula in that box produces the bind pin.\n");
    return 0;
}
