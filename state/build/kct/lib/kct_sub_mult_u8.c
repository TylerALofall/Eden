/* G087 mult_u8 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_mult_u8(long x) { long a; long b; a = x & 255; b = (x * 3 + 41) & 255; return ((a * b) / 255) + 54000; }
