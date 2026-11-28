/* G011 isqrt_u16 - Pure KCT C99 Atom (exact integer sqrt, zero floats, Gemini Turn 2) */
long fn_isqrt_u16(long x) {
    long n;
    long res;
    long bit;
    n = (x & 255) * 137;
    res = 0;
    bit = 16384;
    while (bit > n) { bit = bit >> 2; }
    while (bit != 0) {
        if (n >= res + bit) {
            n = n - (res + bit);
            res = (res >> 1) + bit;
        } else {
            res = res >> 1;
        }
        bit = bit >> 2;
    }
    return res;
}
