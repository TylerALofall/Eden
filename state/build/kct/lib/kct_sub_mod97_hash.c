/* G023 mod97_hash - Pure KCT C99 Atom (ISO 7064 mod-97 check digit step, Gemini Turn 3) */
long fn_mod97_hash(long x) {
    long b;
    b = x & 255;
    return ((b * 37 + 19) % 97) + 3000;
}
