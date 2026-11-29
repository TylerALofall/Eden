/* G052 varint_len - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_varint_len(long x) {
    long v;
    long n;
    v = (x & 255) * (x & 255) + 1;
    n = 1;
    while (v >= 128) {
        v = v >> 7;
        n = n + 1;
    }
    return n * 1000 + (x & 255) + 18000;
}
