/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1b | C0 test t11: int sign extension and char width in one expression */
long main() {
    int i;
    char c;
    long l;
    i = -2000000000;
    c = 200;
    l = i;
    return (l < 0) + (c > 100) * 2 + (i / 1000000000 == -2) * 4;
}
