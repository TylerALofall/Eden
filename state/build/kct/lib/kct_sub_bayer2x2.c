/* G065 bayer2x2 - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_bayer2x2(long x) {
    long b;
    long idx;
    long th;
    long add;
    b = x & 255;
    idx = ((b & 1) << 1) | ((b >> 1) & 1);
    if (idx == 0) { th = 32; }
    else if (idx == 1) { th = 160; }
    else if (idx == 2) { th = 224; }
    else { th = 96; }
    add = 0;
    if (b >= th) { add = 1; }
    return 29000 + (b >> 2) + add;
}
