/* G050 fog_atten - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_fog_atten(long x) {
    long d;
    d = x & 255;
    return (255 * 64) / (64 + d) + 16000;
}
