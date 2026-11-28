/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1d | C0 test t20: recursion and argument order = 27 */
long fact(long n) {
    if (n <= 1) return 1;
    return n * fact(n - 1);
}
long sub3(long a, long b, long c) {
    return a - b * 2 + c * 3;
}
long main() {
    return fact(5) - 100 + sub3(10, 3, 1);
}
