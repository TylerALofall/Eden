/* G041 lz_mask8 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_lz_mask8(long x) {
    long b;
    b = x & 255;
    b = b | (b >> 1);
    b = b | (b >> 2);
    b = b | (b >> 4);
    return b * 100 + (x & 255) + 9000;
}
