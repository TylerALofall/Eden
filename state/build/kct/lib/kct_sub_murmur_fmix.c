/* G064 murmur_fmix - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_murmur_fmix(long x) {
    long h;
    h = (x & 255) * 2654435761;
    h = (h ^ (h >> 16)) & 4294967295;
    return (h & 65535) + 28000;
}
