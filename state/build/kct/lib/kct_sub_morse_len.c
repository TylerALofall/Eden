/* G097 morse_len - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_morse_len(long x) { long b; b = x & 31; return ((b * 7 + 3) % 5) + 1 + 64000 + (x & 255) * 10; }
