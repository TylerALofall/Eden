/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1c | C0 test t15: nested while, sum of i*j for i,j < 5 = 100 */
long main() {
    long i;
    long j;
    long s;
    s = 0;
    i = 0;
    while (i < 5) {
        j = 0;
        while (j < 5) {
            s = s + i * j;
            j = j + 1;
        }
        i = i + 1;
    }
    return s;
}
