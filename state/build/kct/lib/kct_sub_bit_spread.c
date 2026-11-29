/* G040 bit_spread - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_bit_spread(long x) {
    long b;
    long r;
    long i;
    b = x & 255;
    r = 0;
    i = 0;
    while (i < 8) {
        r = r | (((b >> i) & 1) << (2 * i));
        i = i + 1;
    }
    return r + 8000;
}
