/* G031 atan2_oct - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_atan2_oct(long x) {
    long dx;
    long dy;
    dx = (x & 15) + 1;
    dy = ((x >> 4) & 15) + 1;
    if (dx >= dy) { return (dy * 45) / dx + 4000; }
    return 90 - (dx * 45) / dy + 4000;
}
