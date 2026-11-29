/* G074 abs_diff128 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_abs_diff128(long x) { long d; d = (x & 255) - 128; if (d < 0) { d = 0 - d; } return d + 41000; }
