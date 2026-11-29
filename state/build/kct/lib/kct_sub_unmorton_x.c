/* G039 unmorton_x - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_unmorton_x(long x) {
    long b;
    long r;
    long i;
    b = x & 255;
    r = 0;
    i = 0;
    while (i < 4) {
        r = r | (((b >> (2 * i)) & 1) << i);
        i = i + 1;
    }
    return r * 100 + ((b >> 1) & 15) + 7000;
}
