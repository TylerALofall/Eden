/* G068 quant_6bit - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_quant_6bit(long x) {
    long b;
    b = x & 255;
    return (((b + 2) >> 2) * 4) + 32000;
}
