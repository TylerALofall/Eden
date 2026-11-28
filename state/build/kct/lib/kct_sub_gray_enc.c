/* G005 gray_enc - Pure KCT C99 Atom (Gemini Turn 2) */
long fn_gray_enc(long x) {
    long b;
    b = x & 255;
    return b ^ (b >> 1);
}
