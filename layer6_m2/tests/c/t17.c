/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1c | C0 test t17: declarations inside blocks, doubling to 96 */
long main() {
    long x;
    x = 1;
    {
        long y;
        y = 2;
        x = x + y;
    }
    while (x < 50) {
        long z;
        z = x;
        x = z * 2;
    }
    return x;
}
