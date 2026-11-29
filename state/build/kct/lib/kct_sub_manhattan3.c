/* G048 manhattan3 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_manhattan3(long x) {
    long dx;
    long dy;
    long dz;
    dx = (x & 255) - 100;
    if (dx < 0) { dx = 0 - dx; }
    dy = ((x * 3) & 127) - 70;
    if (dy < 0) { dy = 0 - dy; }
    dz = x & 15;
    return dx + dy + dz + 14000;
}
