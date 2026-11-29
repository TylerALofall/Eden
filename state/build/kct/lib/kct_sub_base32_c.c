/* G098 base32_c - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_base32_c(long x) { long v; v = x & 31; if (v < 26) { return 65 + v + 65000; } return 50 + (v - 26) + 65000; }
