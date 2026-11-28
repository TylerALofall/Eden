/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2b | test t31: hex literals 0x 0X, digits a-f A-F, compiled by m2 and by gcc+shim (A-22) */
long sys_write(long fd, char *buf, long n);
char buf[0x10];
long main() {
    long a;
    long b;
    long c;
    a = 0x7fffffff;
    b = 0X1F + 0xa;
    c = 0xABCDEF - 0xabcdee;
    buf[0x0] = 0x4f;
    buf[0X1] = 0x4B;
    buf[0x2] = 0x0a;
    sys_write(1, buf, 0x3);
    if (a != 2147483647) return 1;
    if (0x00000010 != 16) return 2;
    if (c != 1) return 3;
    if (buf[1] != 0x4b) return 4;
    if (0x0 != 0) return 5;
    if (0X00 != 0) return 6;
    if (0x000000000000001 != 1) return 7;
    if (0xFf - 0xfF != 0) return 8;
    return b;
}
