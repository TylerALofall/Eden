/* G016 swap_nibbles - Pure KCT C99 Atom (Gemini Turn 3) */
long fn_swap_nibbles(long x) {
    long b;
    b = x & 255;
    return (((b & 15) << 4) | ((b >> 4) & 15)) + 1000;
}
