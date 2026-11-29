/* G093 totient_u8 - Pure KCT C99 Atom (Gemini Wave 6, 2026-11-28) */
long fn_totient_u8(long x) { long n; long res; long p; n = (x & 127) + 2; res = n; p = 2; while (p * p <= n) { if (n % p == 0) { while (n % p == 0) { n = n / p; } res = res - res / p; } p = p + 1; } if (n > 1) { res = res - res / n; } return res + 60000; }
