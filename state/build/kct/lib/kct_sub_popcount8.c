/* G003 popcount8 - Pure KCT C99 Atom (Gemini Turn 2) */
long fn_popcount8(long x) {
    long b;
    long c;
    b = x & 255;
    c = 0;
    while (b > 0) {
        c = c + (b & 1);
        b = b >> 1;
    }
    return c;
}
