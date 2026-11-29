/* G085 premul_u8 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_premul_u8(long x) { long c; long a; c = (x * 7) & 255; a = x & 255; return ((c * a + 127) / 255) + 52000; }
