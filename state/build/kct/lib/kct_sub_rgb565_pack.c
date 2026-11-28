/* G010 rgb565_pack - Pure KCT C99 Atom (deterministic RGB565 pixel packer, Gemini Turn 2) */
long fn_rgb565_pack(long x) {
    long r5;
    long g6;
    long b5;
    r5 = ((x * 13) >> 3) & 31;
    g6 = ((x * 29 + 7) >> 2) & 63;
    b5 = ((x * 43 + 11) >> 3) & 31;
    return (r5 << 11) | (g6 << 5) | b5;
}
