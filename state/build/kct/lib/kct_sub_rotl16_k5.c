/* G042 rotl16_k5 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_rotl16_k5(long x) {
    long w;
    w = ((x & 255) * 193 + 41) & 65535;
    return (((w << 5) | (w >> 11)) & 65535) ^ 23130;
}
