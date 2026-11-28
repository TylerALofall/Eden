/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2i | test t39: sizeof(type), compiled by m2 and by gcc+shim (A-22) */
long main(void) {
    long n;
    long a[3];
    n = sizeof(char) + sizeof(short) + sizeof(int) + sizeof(long);
    if (n != 15) return 1;
    if (sizeof(unsigned short) != 2) return 2;
    if (sizeof(unsigned) != 4) return 3;
    if (sizeof(unsigned long) != 8) return 4;
    if (sizeof(char *) != 8) return 5;
    if (sizeof(void *) != 8) return 6;
    if (sizeof(long **) != 8) return 7;
    a[2] = 5;
    if (*(long *) ((char *) a + 2 * sizeof(long)) != 5) return 8;
    n = sizeof(long) * 3;
    if (n != 24) return 9;
    return 39;
}
