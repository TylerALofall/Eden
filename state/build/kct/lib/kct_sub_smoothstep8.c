/* G058 smoothstep8 - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_smoothstep8(long x) {
    long t;
    t = x & 255;
    return ((t * t * (765 - 2 * t)) / 65025) + 22000;
}
