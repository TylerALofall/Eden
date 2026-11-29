/* G071 is_prime_u8 - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_is_prime_u8(long x) {
    long n;
    long d;
    long p;
    n = (x & 255) + 2;
    p = 1;
    d = 2;
    while (d * d <= n) {
        if (n % d == 0) { p = 0; break; }
        d = d + 1;
    }
    return p * 1000 + n + 35000;
}
