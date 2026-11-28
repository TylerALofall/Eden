/* G009 dither4x4 - Pure KCT C99 Atom (Bayer 4x4 ordered dither quantizer, Gemini Turn 2) */
long fn_dither4x4(long x) {
    long b;
    long r;
    long c;
    long t;
    b = x & 255;
    r = (b >> 2) & 3;
    c = b & 3;
    t = (((r & 1) << 3) | ((c & 1) << 2) | ((r & 2) << 0) | ((c & 2) >> 1)) * 16;
    if (b >= t) { return (b >> 4) + 1; }
    return b >> 4;
}
