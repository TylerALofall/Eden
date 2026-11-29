/* G020 ctz_byte - Pure KCT C99 Atom (count trailing zeros in 8-bit byte, Gemini Turn 3) */
long fn_ctz_byte(long x) {
    long b;
    long c;
    b = x & 255;
    if (b == 0) { return 900; }
    c = 0;
    while ((b & 1) == 0) {
        c = c + 1;
        b = b >> 1;
    }
    return c * 100 + ((x >> 4) & 15);
}
