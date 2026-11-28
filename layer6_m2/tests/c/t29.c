/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1e | C0 test t29: char wraps (250 + 10 = 4), long to int truncates (4294967301 to 5) = 9 */
long main() {
    char c;
    int i;
    long big;
    c = 250;
    c = c + 10;
    big = 2147483647;
    big = big * 2 + 7;
    i = big;
    return c + i;
}
