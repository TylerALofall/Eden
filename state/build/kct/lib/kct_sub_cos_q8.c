/* G030 cos_q8 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_cos_q8(long x) {
    long a;
    long t;
    a = ((x + 64) & 255) % 128;
    t = a * (128 - a);
    return (t * 256) / 4096 + (((x + 64) & 128) ? -2000 : 2000);
}
