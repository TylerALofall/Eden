/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2d | test t34: cc0 defects D-1 and D-2, fixed in m2 (A-42); written in C0, so cc0 compiles it and its program shows the defect */
char f(long v);
int g(long v);
char f(long v) {
    return v;
}
int g(long v) {
    return v;
}
long main() {
    long v;
    long x;
    char c;
    int i;
    v = 300;
    x = c = v;
    if (x != 44) return 1;
    if (f(300) != 44) return 2;
    v = 65536;
    v = v * 65536 + 1;
    x = i = v;
    if (x != 1) return 3;
    if (g(v) != 1) return 4;
    if ((c = v) != 1) return 5;
    return 34;
}
