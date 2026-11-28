long f(long k) {
    if (k == 1) return -4097;
    if (k == 2) return -4100;
    return 0;
}
long main() {
    long x;
    x = f(1);
    if (x + 4097 != 0) return 1;
    x = f(2);
    if (x != 0 - 4100) return 2;
    if (x >= 0 - 4095) return 3;
    return 7;
}
