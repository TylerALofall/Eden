/* G092 tetra_num - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_tetra_num(long x) { long n; n = (x & 31) + 1; return ((n * (n + 1) * (n + 2)) / 6) + 59000; }
