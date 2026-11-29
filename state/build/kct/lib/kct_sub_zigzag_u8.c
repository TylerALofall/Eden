/* G022 zigzag_u8 - Pure KCT C99 Atom (signed-to-unsigned zigzag encode, Gemini Turn 3) */
long fn_zigzag_u8(long x) {
    long s;
    s = (x & 255) - 64;
    if (s < 0) { return (0 - s) * 2 - 1 + 2000; }
    return s * 2 + 2000;
}
