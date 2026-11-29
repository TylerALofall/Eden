/* G044 hsv_v_est - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_hsv_v_est(long x) {
    long r;
    long g;
    long b;
    long hi;
    long lo;
    r = (x * 5 + 11) & 255;
    g = (x * 9 + 37) & 255;
    b = (x * 13 + 73) & 255;
    hi = r;
    if (g > hi) { hi = g; }
    if (b > hi) { hi = b; }
    lo = r;
    if (g < lo) { lo = g; }
    if (b < lo) { lo = b; }
    return (hi << 8) | (hi - lo);
}
