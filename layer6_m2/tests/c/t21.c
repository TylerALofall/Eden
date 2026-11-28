/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1d | C0 test t21: globals and a pointer swap = 99 */
long g;
long arr[5];
long swap(long *a, long *b) {
    long t;
    t = *a;
    *a = *b;
    *b = t;
    return 0;
}
long main() {
    long x;
    long y;
    x = 3;
    y = 9;
    swap(&x, &y);
    g = x * 10 + y;
    arr[0] = 1;
    arr[4] = 5;
    return g + arr[0] + arr[4];
}
