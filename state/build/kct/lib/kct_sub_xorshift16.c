/* G037 xorshift16 - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_xorshift16(long x) {
    long s;
    s = ((x & 255) * 257 + 1) & 65535;
    s = (s ^ ((s << 7) & 65535)) & 65535;
    s = (s ^ (s >> 9)) & 65535;
    s = (s ^ ((s << 8) & 65535)) & 65535;
    return s;
}
