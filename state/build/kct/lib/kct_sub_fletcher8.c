/* G103 fletcher8 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_fletcher8(long x) { long b; long s1; long s2; b = x & 255; s1 = (b + 17) % 255; s2 = (s1 + b + 31) % 255; return ((s2 << 8) | s1) + 70000; }
