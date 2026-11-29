/* G077 pack_xyz6 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_pack_xyz6(long x) { long px; long py; long pz; px = x & 63; py = (x * 3) & 63; pz = (x * 7) & 63; return ((px << 12) | (py << 6) | pz) + 44000; }
