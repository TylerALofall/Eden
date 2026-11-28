/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1c | C0 test t18: one million iterations, sum of i % 7, mod 256 = 189 */
long main() {
    long i;
    long s;
    i = 0;
    s = 0;
    while (i < 1000000) {
        s = s + i % 7;
        i = i + 1;
    }
    return s % 256;
}
