/* G035 lcm_pair - Pure KCT C99 Atom (Gemini Turn 4, 2026-11-28) */
long fn_lcm_pair(long x) {
    long a;
    long b;
    long u;
    long v;
    long t;
    a = (x & 31) + 3;
    b = ((x >> 3) & 31) + 5;
    u = a;
    v = b;
    while (v != 0) {
        t = u % v;
        u = v;
        v = t;
    }
    return (a / u) * b + 5000;
}
