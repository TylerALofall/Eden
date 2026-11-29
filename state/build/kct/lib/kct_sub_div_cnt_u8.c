/* G094 div_cnt_u8 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_div_cnt_u8(long x) { long n; long d; long c; n = (x & 127) + 1; c = 0; d = 1; while (d <= n) { if (n % d == 0) { c = c + 1; } d = d + 1; } return c * 100 + (x & 127) + 61000; }
