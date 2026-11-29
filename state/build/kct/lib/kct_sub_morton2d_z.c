/* G038 morton2d_z - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_morton2d_z(long x) {
    long px;
    long py;
    long z;
    long i;
    px = x & 15;
    py = (x >> 4) & 15;
    z = 0;
    i = 0;
    while (i < 4) {
        z = z | (((px >> i) & 1) << (2 * i));
        z = z | (((py >> i) & 1) << (2 * i + 1));
        i = i + 1;
    }
    return z + 6000;
}
