long g(long a) {
    if (a == 1) return 5;
    while (a > 3) a = a - 1;
    return a;
}
long main() {
    return g(2);
}
