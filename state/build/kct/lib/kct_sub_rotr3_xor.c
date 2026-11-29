/* G018 rotr3_xor - Pure KCT C99 Atom (Gemini Turn 3) */
long fn_rotr3_xor(long x) {
    long b;
    long r;
    b = x & 255;
    r = ((b >> 3) | ((b & 7) << 5)) & 255;
    return r ^ 165;
}
