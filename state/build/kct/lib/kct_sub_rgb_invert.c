/* G046 rgb_invert - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_rgb_invert(long x) {
    long b;
    b = x & 255;
    return ((255 - b) << 8) | ((b + 128) & 255);
}
