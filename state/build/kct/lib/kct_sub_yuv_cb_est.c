/* G066 yuv_cb_est - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_yuv_cb_est(long x) {
    long r;
    long g;
    long b;
    r = (x * 7) & 255;
    g = (x * 11 + 19) & 255;
    b = (x * 17 + 43) & 255;
    return 128 + (((-43 * r) - (85 * g) + (128 * b)) >> 8) + 30000;
}
