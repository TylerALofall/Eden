/* G007 fnv1a_byte - Pure KCT C99 Atom (FNV-1a 32-bit byte step, Gemini Turn 2) */
long fn_fnv1a_byte(long x) {
    long h;
    long b;
    b = x & 255;
    h = 2166136261 ^ b;
    h = (h * 16777619) & 4294967295;
    return h;
}
