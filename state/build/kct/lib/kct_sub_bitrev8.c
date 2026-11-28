/* G004 bitrev8 - Pure KCT C99 Atom (Gemini Turn 2) */
long fn_bitrev8(long x) {
    long b;
    long r;
    long i;
    b = x & 255;
    r = 0;
    i = 0;
    while (i < 8) {
        r = (r << 1) | (b & 1);
        b = b >> 1;
        i = i + 1;
    }
    return r;
}
