/* G029 sin_q8 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_sin_q8(long x) {
    long a;
    long t;
    a = (x & 255) % 128;
    t = a * (128 - a);
    return (t * 256) / 4096 + ((x & 128) ? -1000 : 1000);
}
