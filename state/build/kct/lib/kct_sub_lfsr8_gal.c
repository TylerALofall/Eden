/* G102 lfsr8_gal - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_lfsr8_gal(long x) { long s; s = (x & 255) | 1; if ((s & 1) != 0) { s = (s >> 1) ^ 184; } else { s = s >> 1; } return s + 69000; }
