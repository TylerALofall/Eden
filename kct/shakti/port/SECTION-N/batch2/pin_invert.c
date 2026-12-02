/* pin_invert.c - KCT port of SECTION-N/pin_invert.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (stdio.h/stdlib.h/stdint.h, qsort, structs, casts, ULL).
 * Ported to KCT C99: static parallel arrays + iterative merge sort, zero standard headers, zero heap, whole numbers only.
 */
long sys_write(long fd, char *buf, long n);

#define HALF 65536

unsigned long g_state[HALF];
unsigned long g_low[HALF];
unsigned long tmp_state[HALF];
unsigned long tmp_low[HALF];
unsigned long g_basis;
unsigned long g_prime;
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
void out_hex8(unsigned long v) {
    long i; long nib; char hb[9];
    i = 7;
    while (i >= 0) {
        nib = v & 15;
        if (nib < 10) hb[i] = 48 + nib; else hb[i] = 55 + nib;
        v = v >> 4;
        i = i - 1;
    }
    hb[8] = 0; out_s(hb);
}
unsigned long make64(unsigned long hi, unsigned long lo) { return (hi << 32) | lo; }

unsigned long prime_inverse(void) {
    unsigned long x; long k;
    x = 1; k = 0;
    while (k < 6) { x = x * (2 - g_prime * x); k = k + 1; }
    return x;
}

void sort_back(void) {
    long w; long lo; long mid; long hi; long a; long b; long t; long i;
    w = 1;
    while (w < HALF) {
        lo = 0;
        while (lo < HALF) {
            mid = lo + w; if (mid > HALF) mid = HALF;
            hi = lo + w + w; if (hi > HALF) hi = HALF;
            a = lo; b = mid; t = lo;
            while (a < mid && b < hi) {
                if (g_state[b] < g_state[a]) {
                    tmp_state[t] = g_state[b]; tmp_low[t] = g_low[b]; b = b + 1;
                } else {
                    tmp_state[t] = g_state[a]; tmp_low[t] = g_low[a]; a = a + 1;
                }
                t = t + 1;
            }
            while (a < mid) { tmp_state[t] = g_state[a]; tmp_low[t] = g_low[a]; a = a + 1; t = t + 1; }
            while (b < hi)  { tmp_state[t] = g_state[b]; tmp_low[t] = g_low[b]; b = b + 1; t = t + 1; }
            lo = hi;
        }
        i = 0;
        while (i < HALF) { g_state[i] = tmp_state[i]; g_low[i] = tmp_low[i]; i = i + 1; }
        w = w + w;
    }
}

long solve32(char *label, unsigned long start, unsigned long target, unsigned long pinv) {
    long b0; long b1; long b2; long b3; long n; long idx;
    unsigned long h3; unsigned long h1; unsigned long h2; unsigned long v;
    long lo; long hi; long mid; long at;

    n = 0; idx = 0;
    b0 = 0;
    while (b0 < 256) {
        h3 = (target * pinv) ^ b0;
        b1 = 0;
        while (b1 < 256) {
            g_state[idx] = (h3 * pinv) ^ b1;
            g_low[idx] = (b1 << 8) | b0;
            idx = idx + 1;
            b1 = b1 + 1;
        }
        b0 = b0 + 1;
    }
    sort_back();

    b3 = 0;
    while (b3 < 256) {
        h1 = (start ^ b3) * g_prime;
        b2 = 0;
        while (b2 < 256) {
            h2 = (h1 ^ b2) * g_prime;
            lo = 0; hi = HALF - 1; at = -1;
            while (lo <= hi) {
                mid = lo + (hi - lo) / 2;
                if (g_state[mid] == h2) { at = mid; break; }
                if (g_state[mid] < h2) lo = mid + 1; else hi = mid - 1;
            }
            if (at >= 0) {
                while (at > 0 && g_state[at - 1] == h2) at = at - 1;
                while (at < HALF && g_state[at] == h2) {
                    v = (b3 << 24) | (b2 << 16) | g_low[at];
                    out_s("    SOLVED  "); out_s(label); out_s("  value = "); out_u(v);
                    out_s("  (0x"); out_hex8(v); out_s(")\n");
                    n = n + 1; at = at + 1;
                }
            }
            b2 = b2 + 1;
        }
        b3 = b3 + 1;
    }
    return n;
}

int main(void) {
    unsigned long target; unsigned long pinv; unsigned long start_be4; unsigned long start_be8;
    long total; long k;
    g_basis = make64(0xCBF29CE4, 0x84222325);
    g_prime = make64(0x100, 0x1B3);
    target = make64(0xCD621D2B, 0x4B9E96CC);
    pinv = prime_inverse();
    total = 0;

    out_s("PRIME * PRIME_INVERSE = "); out_u(g_prime * pinv); out_s("   (must be 1)\n");
    out_s("target = bind frozen pin CD621D2B4B9E96CC\n\n");

    start_be4 = g_basis;
    start_be8 = g_basis;
    k = 0; while (k < 4) { start_be8 = start_be8 * g_prime; k = k + 1; }

    out_s("  searching EVERY 32-bit value, be4 framing:\n");
    total = total + solve32("be4(v)", start_be4, target, pinv);
    out_s("  searching EVERY 32-bit value, be8 framing:\n");
    total = total + solve32("be8(v)", start_be8, target, pinv);

    out_s("\n  values found: "); out_u(total); out_s("\n");
    if (total == 0) {
        out_s("\n  PROVEN: no single value below 2^32 produces this pin at\n");
        out_s("  either width. Not sampled - every value was covered.\n");
    }
    return 0;
}
