/* G024 lerp_u8 - Pure KCT C99 Atom (integer linear blend 0..255, Gemini Turn 3) */
long fn_lerp_u8(long x) {
    long b;
    b = x & 255;
    return ((b * 192) + ((255 - b) * 32)) >> 8;
}
