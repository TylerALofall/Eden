/* G078 rgb332_pack - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_rgb332_pack(long x) { long r; long g; long b; r = (x >> 5) & 7; g = ((x * 3) >> 5) & 7; b = (x * 5) & 3; return (r << 5) | (g << 2) | b | 45056; }
