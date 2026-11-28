/* G012 clamp_s8 - Pure KCT C99 Atom (color channel ramp & clamp 0..255, Gemini Turn 2) */
long fn_clamp_s8(long x) {
    long v;
    v = ((x & 255) * 4) - 120;
    if (v < 0) { return 0; }
    if (v > 255) { return 255; }
    return v;
}
