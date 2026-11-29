/* G079 rgb444_pack - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_rgb444_pack(long x) { long r; long g; long b; r = (x * 5) & 15; g = (x * 9 + 3) & 15; b = (x * 13 + 7) & 15; return ((r << 8) | (g << 4) | b) + 46000; }
