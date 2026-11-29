/* G049 chebyshev3 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_chebyshev3(long x) {
    long dx;
    long dy;
    long dz;
    long m;
    dx = (x & 255) - 74;
    if (dx < 0) { dx = 0 - dx; }
    dy = ((x * 5) & 127) - 28;
    if (dy < 0) { dy = 0 - dy; }
    dz = (x >> 2) & 31;
    m = dx;
    if (dy > m) { m = dy; }
    if (dz > m) { m = dz; }
    return m + 15000;
}
