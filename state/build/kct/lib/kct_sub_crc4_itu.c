/* G100 crc4_itu - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_crc4_itu(long x) { long c; long i; c = x & 15; i = 0; while (i < 4) { if ((c & 8) != 0) { c = ((c << 1) ^ 3) & 15; } else { c = (c << 1) & 15; } i = i + 1; } return c + 67000 + (x & 255) * 16; }
