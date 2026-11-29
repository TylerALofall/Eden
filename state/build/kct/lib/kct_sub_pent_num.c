/* G089 pent_num - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_pent_num(long x) { long n; n = (x & 127) + 1; return ((n * (3 * n - 1)) / 2) + 56000; }
