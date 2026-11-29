/* G021 rgb_sepia - Pure KCT C99 Atom (integer sepia tone channel mix, Gemini Turn 3) */
long fn_rgb_sepia(long x) {
    long b;
    long r;
    long g;
    b = x & 255;
    r = (b * 101 + 200) >> 8;
    g = (b * 197 + 100) >> 8;
    return (r << 8) | g;
}
