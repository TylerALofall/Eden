/* NOTE 101 - THE TUNNEL MAP v1.2 | LAYER 6 STEP 6.2g | test t37: void functions, return;, (void) parameter lists, compiled by m2 and by gcc+shim (A-22) */
long sys_write(long fd, char *buf, long n);
long total;
void add(long v);
void bump(void);
long get(void);
void say(char *s, long n);
void add(long v) {
    if (v < 0) return;
    total = total + v;
}
void bump(void) {
    total++;
}
long get(void) {
    return total;
}
void say(char *s, long n) {
    sys_write(1, s, n);
    return;
}
long main(void) {
    long i;
    for (i = -3; i <= 5; i++) add(i);
    if (get() != 15) return 1;
    bump();
    bump();
    if (total != 17) return 2;
    say("void\n", 5);
    for (bump(); total < 25; bump()) {
    }
    if (total != 25) return 3;
    return get() + 12;
}
