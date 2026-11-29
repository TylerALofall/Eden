/* G017 parity_even - Pure KCT C99 Atom (Gemini Turn 3) */
long fn_parity_even(long x) {
    long b;
    long p;
    b = x & 255;
    p = 0;
    while (b > 0) {
        p = p ^ (b & 1);
        b = b >> 1;
    }
    return (p * 1000) + (x & 255);
}
