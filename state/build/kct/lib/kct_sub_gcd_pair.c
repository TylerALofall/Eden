/* G034 gcd_pair - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_gcd_pair(long x) {
    long a;
    long b;
    long t;
    a = (x & 255) + 12;
    b = ((x * 5) & 255) + 18;
    while (b != 0) {
        t = a % b;
        a = b;
        b = t;
    }
    return a * 100 + (x & 63);
}
