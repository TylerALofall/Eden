/* G008 luma_rgb - Pure KCT C99 Atom (BT.601 integer photo->pixel luma, Gemini Turn 2) */
long fn_luma_rgb(long x) {
    long r;
    long g;
    long b;
    r = (x * 3) & 255;
    g = (x * 5 + 17) & 255;
    b = (x * 7 + 53) & 255;
    return (77 * r + 150 * g + 29 * b) >> 8;
}
