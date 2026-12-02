/* pin_hunt.c - KCT port of SECTION-N/pin_hunt.c (Shakti_No_Dream_WithOut_The_Team @ 77d4af3).
 * Original refused at m2 error 20 (stdio.h/stdint.h/stddef.h, ULL, casts, for/++).
 * Ported to KCT C99: zero standard headers, zero heap, whole numbers only.
 */
long sys_write(long fd, char *buf, long n);

#define BIND_MAX_BINDINGS 256
#define BIND_HASH_BYTES     8
#define BIND_MOMENT_BYTES  16
#define TET_CELLS          80
#define TET_WHEEL       15120

unsigned long g_basis;
unsigned long g_prime;
unsigned long g_target;

long slen(char *s) { long n; n = 0; while (s[n]) n = n + 1; return n; }
void out_s(char *s) {
    long n; long k; n = slen(s);
    while (n > 0) { k = sys_write(1, s, n); if (k <= 0) return; s = s + k; n = n - k; }
}
void out_pad58(char *s) { long i; out_s(s); i = slen(s); while (i < 58) { out_s(" "); i = i + 1; } }
void out_hex64(unsigned long v) {
    long i; long nib; char hb[17];
    i = 15;
    while (i >= 0) {
        nib = v & 15;
        if (nib < 10) hb[i] = 48 + nib; else hb[i] = 55 + nib;
        v = v >> 4;
        i = i - 1;
    }
    hb[16] = 0; out_s(hb);
}
unsigned long make64(unsigned long hi, unsigned long lo) { return (hi << 32) | lo; }

unsigned long fnv(unsigned long h, char *d, long n) {
    long i; unsigned long bv; i = 0;
    while (i < n) {
        bv = d[i] & 255;
        h = h ^ bv;
        h = h * g_prime;
        i = i + 1;
    }
    return h;
}
void be8(char *o, unsigned long v) {
    long k; k = 0;
    while (k < 8) { o[k] = (v >> (56 - 8 * k)) & 255; k = k + 1; }
}
void be4(char *o, unsigned long v) {
    long k; k = 0;
    while (k < 4) { o[k] = (v >> (24 - 8 * k)) & 255; k = k + 1; }
}
void show(char *what, unsigned long got) {
    out_s("  "); out_pad58(what); out_s(" "); out_hex64(got); out_s("  ");
    if (got == g_target) out_s("<== MATCHES FROZEN PIN");
    out_s("\n");
}

int main(void) {
    char b[8];
    unsigned long h;
    g_basis = make64(0xCBF29CE4, 0x84222325);
    g_prime = make64(0x100, 0x1B3);
    g_target = make64(0xCD621D2B, 0x4B9E96CC);

    out_s("bind frozen pin (from Kimi's own header comment): CD621D2B4B9E96CC\n\n");

    be4(b, BIND_MAX_BINDINGS); show("A  be4(MAX_BINDINGS), len 4   [the code as pasted]", fnv(g_basis, b, 4));
    be8(b, BIND_MAX_BINDINGS); show("B  be8(MAX_BINDINGS), len 8", fnv(g_basis, b, 8));

    h = g_basis;
    be8(b, BIND_MAX_BINDINGS); h = fnv(h, b, 8);
    be8(b, BIND_HASH_BYTES);   h = fnv(h, b, 8);
    be8(b, BIND_MOMENT_BYTES); h = fnv(h, b, 8);
    show("C  be8(MAX, HASH_BYTES, MOMENT_BYTES)", h);

    h = g_basis;
    be4(b, BIND_MAX_BINDINGS); h = fnv(h, b, 4);
    be4(b, BIND_HASH_BYTES);   h = fnv(h, b, 4);
    be4(b, BIND_MOMENT_BYTES); h = fnv(h, b, 4);
    show("D  be4(MAX, HASH_BYTES, MOMENT_BYTES)", h);

    h = g_basis;
    be8(b, BIND_MAX_BINDINGS); h = fnv(h, b, 8);
    be8(b, TET_CELLS);         h = fnv(h, b, 8);
    show("E  be8(MAX_BINDINGS, TET_CELLS)", h);

    h = g_basis;
    be8(b, BIND_MAX_BINDINGS); h = fnv(h, b, 8);
    be8(b, TET_CELLS);         h = fnv(h, b, 8);
    be8(b, TET_WHEEL);         h = fnv(h, b, 8);
    show("F  be8(MAX_BINDINGS, TET_CELLS, TET_WHEEL)", h);

    show("G  fnv over the ASCII text \"eden_bind\"", fnv(g_basis, "eden_bind", 9));
    show("H  fnv over the ASCII text \"bind\"", fnv(g_basis, "bind", 4));

    out_s("\nIf no line above matches, the frozen pin cannot be reproduced\n");
    out_s("from the constants in the file, and one of the two is wrong.\n");
    return 0;
}
