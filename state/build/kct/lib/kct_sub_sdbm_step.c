/* G063 sdbm_step - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_sdbm_step(long x) {
    long b;
    long h;
    b = x & 255;
    h = b + ((b * 17) << 6) + ((b * 13) << 16) - b;
    return (h & 16777215) + 27000;
}
