/* G081 sobel_gx1 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_sobel_gx1(long x) { long a; long c; long d; a = (x * 3) & 255; c = (x * 7 + 11) & 255; d = c - a; if (d < 0) { d = 0 - d; } return d + 48000; }
