/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.1d | C0 test t22: int array, loops, char array output = 29 and OK */
long sys_write(long fd, char *buf, long n);
int squares[10];
long main() {
    long i;
    long s;
    char buf[8];
    i = 0;
    while (i < 10) {
        squares[i] = i * i;
        i = i + 1;
    }
    s = 0;
    i = 0;
    while (i < 10) {
        s = s + squares[i];
        i = i + 1;
    }
    buf[0] = 'O';
    buf[1] = 'K';
    buf[2] = '\n';
    sys_write(1, buf, 3);
    return s % 256;
}
