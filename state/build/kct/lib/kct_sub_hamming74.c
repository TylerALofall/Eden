/* G096 hamming74 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_hamming74(long x) { long d0; long d1; long d2; long d3; long p0; long p1; long p2; d0 = x & 1; d1 = (x >> 1) & 1; d2 = (x >> 2) & 1; d3 = (x >> 3) & 1; p0 = d0 ^ d1 ^ d3; p1 = d0 ^ d2 ^ d3; p2 = d1 ^ d2 ^ d3; return ((p0 << 6) | (p1 << 5) | (d0 << 4) | (p2 << 3) | (d1 << 2) | (d2 << 1) | d3) + 63000; }
