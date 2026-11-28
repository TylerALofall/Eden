/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1d | C0 test t24: pointer arithmetic on int and long, nested calls = 91 */
long add(long a, long b) {
    return a + b;
}
long main() {
    int v[4];
    int *p;
    long w[3];
    long *q;
    v[0] = 10;
    v[1] = 20;
    v[2] = 30;
    v[3] = 40;
    p = v;
    p = p + 2;
    w[0] = 100;
    w[1] = 200;
    w[2] = 300;
    q = w + 1;
    return add(add(*p, p[1]), *q / 10 + (q - w));
}
