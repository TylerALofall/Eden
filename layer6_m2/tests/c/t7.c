/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1b | C0 test t7: comparisons and logic */
long main() {
    long a;
    long b;
    a = 7;
    b = 3;
    return (a < b) + (a > b) * 2 + (a == 7) * 4 + (b != 3) * 8
         + (a <= 7) * 16 + (b >= 4) * 32 + (a && b) * 64 + (0 || b) * 128;
}
