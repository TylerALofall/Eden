/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1b | C0 test t6: arithmetic precedence */
long main() {
    long a;
    long b;
    a = 7;
    b = 3;
    return a * b + a / b - a % b + -b * 2;
}
