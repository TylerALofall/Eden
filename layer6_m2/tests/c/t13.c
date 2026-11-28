/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1c | C0 test t13: while loop, sum 1..10 = 55 */
long main() {
    long i;
    long s;
    i = 1;
    s = 0;
    while (i <= 10) {
        s = s + i;
        i = i + 1;
    }
    return s;
}
