/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1c | C0 test t16: gcd(1071, 462) = 21 by while and % */
long main() {
    long a;
    long b;
    long t;
    a = 1071;
    b = 462;
    while (b != 0) {
        t = a % b;
        a = b;
        b = t;
    }
    if (a == 21) return a;
    return 0;
}
