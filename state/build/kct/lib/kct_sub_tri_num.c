/* G088 tri_num - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_tri_num(long x) { long n; n = (x & 255) + 1; return ((n * (n + 1)) / 2) + 55000; }
