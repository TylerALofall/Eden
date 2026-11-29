/* G072 sin_q8_v2 - Pure KCT C99 Atom (fixed-point Q8 sine, Gemini Wave 5) */
long fn_sin_q8_v2(long x) {
    long a;
    long t;
    a = (x & 255) % 128;
    t = (a * (128 - a) * 256) / 4096;
    if ((x & 128) != 0) { return t - 1000; }
    return t + 1000;
}
