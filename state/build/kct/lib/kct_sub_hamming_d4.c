/* G025 hamming_d4 - Pure KCT C99 Atom (Hamming distance from 0x55, Gemini Turn 3) */
long fn_hamming_d4(long x) {
    long d;
    long c;
    d = (x & 255) ^ 85;
    c = 0;
    while (d > 0) {
        c = c + (d & 1);
        d = d >> 1;
    }
    return c * 250 + (x & 255);
}
