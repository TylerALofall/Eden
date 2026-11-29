/* G060 dot3_q4 - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_dot3_q4(long x) {
    long vx;
    long vy;
    long vz;
    vx = (x & 15) - 7;
    vy = ((x >> 4) & 15) - 7;
    vz = ((x * 3) & 15) - 7;
    return vx * 5 + vy * 11 + vz * 13 + 24000;
}
