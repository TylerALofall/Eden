/* G069 fib_mod251 - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_fib_mod251(long x) {
    long n;
    long a;
    long b;
    long t;
    long i;
    n = (x & 31) + 4;
    a = 0;
    b = 1;
    i = 0;
    while (i < n) {
        t = (a + b) % 251;
        a = b;
        b = t;
        i = i + 1;
    }
    return a + 33000;
}
