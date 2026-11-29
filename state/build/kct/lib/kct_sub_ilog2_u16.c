/* G033 ilog2_u16 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_ilog2_u16(long x) {
    long n;
    long k;
    n = (x & 255) * 97 + 1;
    k = 0;
    while (n > 1) {
        n = n >> 1;
        k = k + 1;
    }
    return k * 1000 + (x & 255);
}
