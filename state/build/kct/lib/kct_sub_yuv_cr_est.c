/* G067 yuv_cr_est - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_yuv_cr_est(long x) {
    long r;
    long g;
    long b;
    r = (x * 7) & 255;
    g = (x * 11 + 19) & 255;
    b = (x * 17 + 43) & 255;
    return 128 + (((128 * r) - (107 * g) - (21 * b)) >> 8) + 31000;
}
