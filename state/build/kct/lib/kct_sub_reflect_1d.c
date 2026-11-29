/* G061 reflect_1d - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_reflect_1d(long x) {
    long p;
    p = (x * 7) % 398;
    if (p >= 200) { p = 398 - p; }
    return p + 25000;
}
