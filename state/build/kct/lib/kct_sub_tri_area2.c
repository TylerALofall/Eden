/* G059 tri_area2 - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_tri_area2(long x) {
    long ax;
    long ay;
    long bx;
    long by;
    long c;
    ax = (x & 31) + 4;
    ay = ((x >> 2) & 31) + 7;
    bx = ((x * 3) & 31) + 9;
    by = ((x * 5) & 31) + 2;
    c = ax * by - ay * bx;
    if (c < 0) { c = 0 - c; }
    return c + 23000;
}
