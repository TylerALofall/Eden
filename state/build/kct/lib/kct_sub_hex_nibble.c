/* G099 hex_nibble - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_hex_nibble(long x) { long v; v = x & 15; if (v < 10) { return 48 + v + 66000; } return 87 + v + 66000; }
