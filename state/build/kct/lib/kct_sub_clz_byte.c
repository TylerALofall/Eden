/* G019 clz_byte - Pure KCT C99 Atom (count leading zeros in 8-bit byte, Gemini Turn 3) */
long fn_clz_byte(long x) {
    long b;
    long c;
    b = x & 255;
    if (b == 0) { return 800; }
    c = 0;
    while ((b & 128) == 0) {
        c = c + 1;
        b = (b << 1) & 255;
    }
    return c * 100 + (x & 15);
}
