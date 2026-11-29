/* G043 srgb_gamma - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_srgb_gamma(long x) {
    long b;
    b = x & 255;
    return ((b * b) / 255) + 11000;
}
