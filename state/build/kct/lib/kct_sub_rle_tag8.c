/* G051 rle_tag8 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_rle_tag8(long x) {
    long b;
    long run;
    b = x & 255;
    run = (b & 31) + 1;
    return ((run << 8) | (b ^ 90)) + 17000;
}
