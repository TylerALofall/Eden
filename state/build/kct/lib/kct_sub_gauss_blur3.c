/* G083 gauss_blur3 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_gauss_blur3(long x) { long a; long b; long c; a = x & 255; b = (x * 3 + 5) & 255; c = (x * 5 + 11) & 255; return ((a + 2 * b + c) >> 2) + 50000; }
