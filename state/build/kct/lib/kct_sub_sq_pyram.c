/* G091 sq_pyram - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_sq_pyram(long x) { long n; n = (x & 31) + 1; return ((n * (n + 1) * (2 * n + 1)) / 6) + 58000; }
