/* G090 hex_num - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_hex_num(long x) { long n; n = (x & 127) + 1; return (n * (2 * n - 1)) + 57000; }
