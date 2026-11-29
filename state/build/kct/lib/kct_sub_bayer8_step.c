/* G080 bayer8_step - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_bayer8_step(long x) { long b; b = x & 255; return ((b >> 5) * 36) + 47000; }
