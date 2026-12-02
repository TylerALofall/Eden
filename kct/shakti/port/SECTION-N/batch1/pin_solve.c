/* pin_solve.c - KCT port of SECTION-N/pin_solve.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (stdint.h, stdio.h, struct array init, ULL, casts).
 * Ported to KCT C99: 64-bit unsigned long arithmetic, zero standard headers, zero heap, zero float.
 */
long sys_write(long fd, char *buf, long n);

unsigned long fpins[7];
long hit[7];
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
void out_pad10(char *s) { long i; out_s(s); i = slen(s); while (i < 10) { out_s(" "); i = i + 1; } }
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
char *pin_name(long k) {
    if (k == 0) return "pulse";     if (k == 1) return "bind";
    if (k == 2) return "veins";     if (k == 3) return "witness";
    if (k == 4) return "sovereign"; if (k == 5) return "school";
    return "phase";
}
void init_pins(void) {
    fpins[0] = make64(0x578A170B, 0x6412E9FA);
    fpins[1] = make64(0xCD621D2B, 0x4B9E96CC);
    fpins[2] = make64(0xA8C77832, 0x28196045);
    fpins[3] = make64(0xA8BA6032, 0x280EAD21);
    fpins[4] = make64(0xA8C49232, 0x2817569C);
    fpins[5] = make64(0xA8AD5032, 0x28040795);
    fpins[6] = make64(0xA8919832, 0x27EC0735);
}

int main(void) {
    unsigned long basis; unsigned long prime; unsigned long v; unsigned long h;
    long width; long b; long k;
    init_pins();
    basis = make64(0xCBF29CE4, 0x84222325);
    prime = make64(0x100, 0x1B3);
    k = 0; while (k < 7) { hit[k] = 0; k = k + 1; }

    out_s("searching values 0..4000000 at every big-endian width 1..8\n\n");

    width = 1;
    while (width <= 8) {
        v = 0;
        while (v <= 4000000) {
            h = basis;
            b = width - 1;
            while (b >= 0) {
                h = h ^ ((v >> (8 * b)) & 255);
                h = h * prime;
                b = b - 1;
            }
            k = 0;
            while (k < 7) {
                if (h == fpins[k]) {
                    out_s("  "); out_pad10(pin_name(k)); out_s(" pin "); out_hex64(fpins[k]);
                    out_s("  =  fnv1a64( be"); out_u(width); out_s("("); out_u(v); out_s(") )\n");
                    hit[k] = hit[k] + 1;
                }
                k = k + 1;
            }
            v = v + 1;
        }
        width = width + 1;
    }

    out_s("\nunsolved:");
    k = 0;
    while (k < 7) {
        if (hit[k] == 0) { out_s(" "); out_s(pin_name(k)); }
        k = k + 1;
    }
    out_s("\n");
    return 0;
}
