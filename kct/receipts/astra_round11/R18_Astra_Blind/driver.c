/* Test-only. fd 3 supplies a one-byte case selector. */
long kct_fdinfo(int fd, struct kct_obj *dst);
long sys_read(long fd, char *buf, long count);
long sys_write(long fd, char *buf, long count);
#define GUARD_ARRAY_CAP 16
long main(void)
{
    char area[GUARD_ARRAY_CAP];
    char key;
    char next;
    struct kct_obj out;
    struct kct_obj *handle;
    char *base;
    unsigned long cap;
    long expected;
    long actual;
    long i;
    i = 0;
    while (i < GUARD_ARRAY_CAP) {
        area[i] = 165;
        i++;
    }
    if (sys_read(3, &key, 1) != 1) return 10;
    base = area + 1;
    cap = KCT_FDINFO_CAP;
    handle = &out;
    expected = 0;
    if (key == 'L') cap = GUARD_ARRAY_CAP - 2;
    if (key == 'C') expected = -9;
    if (key == 'H') { handle = 0; expected = -4101; }
    if (key == 'B') { base = 0; cap = 0; expected = -4101; }
    if (key == 'S') { cap = 8; expected = -4102; }
    if (key == 'Z') { cap = 0; expected = -4102; }
    out.base = base;
    out.cap = cap;
    actual = kct_fdinfo(0, handle);
    if (actual != expected) return 11;
    if (out.base != base || out.cap != cap) return 12;
    if (key == 'P' || key == 'O') {
        if (sys_read(0, &next, 1) != 1) return 13;
        if (next != 'X') return 14;
        if (sys_read(0, &next, 1) != 0) return 15;
    }
    if (key == 'N' || key == 'E') {
        if (sys_read(0, &next, 1) != 0) return 16;
    }
    if (sys_write(1, area, GUARD_ARRAY_CAP) != GUARD_ARRAY_CAP) return 17;
    return 0;
}
