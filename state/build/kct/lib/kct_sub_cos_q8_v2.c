/* G073 cos_q8_v2 - Pure KCT C99 Atom (fixed-point Q8 cosine, Gemini Wave 5) */
long fn_cos_q8_v2(long x) {
    long a;
    long t;
    a = ((x + 64) & 255) % 128;
    t = (a * (128 - a) * 256) / 4096;
    if (((x + 64) & 128) != 0) { return t - 2000; }
    return t + 2000;
}
