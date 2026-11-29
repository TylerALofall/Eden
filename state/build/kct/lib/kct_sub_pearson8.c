/* G101 pearson8 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_pearson8(long x) { long b; b = x & 255; return (((b * 167 + 13) ^ (b >> 3)) & 255) + 68000; }
