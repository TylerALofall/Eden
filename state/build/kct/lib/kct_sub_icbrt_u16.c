/* G032 icbrt_u16 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_icbrt_u16(long x) {
    long n;
    long r;
    n = (x & 255) * 211 + 17;
    r = 0;
    while ((r + 1) * (r + 1) * (r + 1) <= n) {
        r = r + 1;
    }
    return r * 10 + (n - r * r * r);
}
