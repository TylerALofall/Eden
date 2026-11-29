/* G047 box_vol_u8 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_box_vol_u8(long x) {
    long wx;
    long wy;
    long wz;
    wx = (x & 7) + 1;
    wy = ((x >> 3) & 7) + 1;
    wz = ((x >> 6) & 3) + 2;
    return wx * wy * wz + 13000;
}
