/* G036 adler8_mix - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_adler8_mix(long x) {
    long b;
    long s1;
    long s2;
    b = x & 255;
    s1 = (1 + b) % 251;
    s2 = (s1 + b * 3 + 7) % 251;
    return (s2 << 8) | s1;
}
