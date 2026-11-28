/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1e | C0 test t28: fib(20) % 256 = 109, six arguments, char ** and an array of strings */
long fib(long n) {
    if (n < 2) return n;
    return fib(n - 1) + fib(n - 2);
}
long six(long a, long b, long c, long d, long e, long f) {
    return a * 100000 + b * 10000 + c * 1000 + d * 100 + e * 10 + f;
}
long first_char(char **list, long i) {
    return list[i][0];
}
char *names[3];
long main() {
    long s;
    names[0] = "alpha";
    names[1] = "beta";
    names[2] = "gamma";
    s = six(1, 2, 3, 4, 5, 6);
    if (s != 123456) return 1;
    if (first_char(names, 1) != 'b') return 2;
    if (first_char(names, 2) != 'g') return 3;
    return fib(20) % 256;
}
