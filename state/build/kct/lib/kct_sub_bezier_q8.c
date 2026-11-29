/* G057 bezier_q8 - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_bezier_q8(long x) {
    long t;
    long u;
    t = x & 255;
    u = 255 - t;
    return ((u * u * 20) + (2 * u * t * 240) + (t * t * 80)) / 65025 + 21000;
}
