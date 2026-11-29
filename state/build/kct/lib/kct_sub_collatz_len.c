/* G070 collatz_len - Pure KCT C99 Atom (Gemini Turn 5, 2026-11-28) */
long fn_collatz_len(long x) {
    long n;
    long s;
    n = (x & 255) + 1;
    s = 0;
    while (n > 1 && s < 200) {
        if ((n & 1) == 0) { n = n >> 1; }
        else { n = n * 3 + 1; }
        s = s + 1;
    }
    return s * 10 + (x & 7) + 34000;
}
