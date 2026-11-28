/*
DRIVER      slice2_driver.c (ROUND 7, Task 7-A v2 - Gemini)
PURPOSE     Self-contained 16-vector check for kct_read and kct_write.
            Reads fixed 12-byte input "HELLO WORLD\n" from fd 0; writes
            deterministic verdicts and captured payload to fd 1.
*/

long sys_read(long fd, char *buf, long n);
long sys_write(long fd, char *buf, long n);

struct kct_obj {
    char *base;
    unsigned long cap;
};

long kct_read(long fd, struct kct_obj *dst, unsigned long doff, unsigned long n);
long kct_write(long fd, struct kct_obj *src, unsigned long soff, unsigned long n);

char outb[1024];
long outn;

void put_c(long c)
{
    if (outn < 1024) {
        outb[outn] = (char)c;
        outn = outn + 1;
    }
}

void put_s(char *s)
{
    long i;
    i = 0;
    while (s[i] != 0) {
        put_c(s[i]);
        i = i + 1;
    }
}

void put_num(long v)
{
    char d[32];
    long k;
    unsigned long u;
    if (v < 0) {
        put_c(45);
        u = (unsigned long)(0 - v);
    } else {
        u = (unsigned long)v;
    }
    if (u == 0) {
        put_c(48);
        return;
    }
    k = 0;
    while (u > 0) {
        d[k] = (char)(48 + (u % 10));
        u = u / 10;
        k = k + 1;
    }
    while (k > 0) {
        k = k - 1;
        put_c(d[k]);
    }
}

void put_line(char *tag, long r)
{
    put_s(tag);
    put_c(32);
    put_num(r);
    put_c(10);
}

void flush_out(void)
{
    if (outn > 0) {
        sys_write(1, outb, outn);
        outn = 0;
    }
}

int main(void)
{
    char buf[16];
    struct kct_obj o;
    struct kct_obj z;
    long i;
    long r;
    long canary_ok;

    outn = 0;
    i = 0;
    while (i < 16) {
        buf[i] = 35;
        i = i + 1;
    }
    o.base = buf;
    o.cap = 16;
    z.base = 0;
    z.cap = 16;

    /* V1..V4: failed read checks must return -4097/-4099 and make ZERO syscalls */
    r = kct_read(0, 0, 0, 4);
    put_line("V01_R_NULL_OBJ", r);

    r = kct_read(0, &z, 0, 4);
    put_line("V02_R_NULL_BASE", r);

    r = kct_read(0, &o, 17, 0);
    put_line("V03_R_DOFF_GT_CAP", r);

    r = kct_read(0, &o, 10, 7);
    put_line("V04_R_N_GT_ROOM", r);

    /* V5: read 5 bytes ("HELLO") at doff=2; proves V1..V4 did not consume fd 0 */
    r = kct_read(0, &o, 2, 5);
    put_line("V05_R_5_AT_2", r);

    /* V6: zero-byte read at doff == cap on valid fd 0 */
    r = kct_read(0, &o, 16, 0);
    put_line("V06_R_ZERO_AT_END", r);

    /* V7..V8: bad fd (-1) with n=4 and n=0 -> both must return kernel -EBADF (-9) */
    r = kct_read(-1, &o, 0, 4);
    put_line("V07_R_BADFD_N4", r);

    r = kct_read(-1, &o, 0, 0);
    put_line("V08_R_BADFD_N0", r);

    /* V9: read remaining 7 bytes (" WORLD\n") at doff=7, then EOF read -> 0 */
    r = kct_read(0, &o, 7, 7);
    put_line("V09A_R_7_AT_7", r);

    r = kct_read(0, &o, 14, 2);
    put_line("V09B_R_EOF", r);

    /* Verify guard canaries buf[0], buf[1], buf[14], buf[15] are untouched ('#') */
    canary_ok = 1;
    if (buf[0] != 35) canary_ok = 0;
    if (buf[1] != 35) canary_ok = 0;
    if (buf[14] != 35) canary_ok = 0;
    if (buf[15] != 35) canary_ok = 0;
    put_line("CANARY_INTACT", canary_ok);

    /* V10..V13: failed write checks must return -4098/-4100 and make ZERO syscalls */
    r = kct_write(1, 0, 0, 4);
    put_line("V10_W_NULL_OBJ", r);

    r = kct_write(1, &z, 0, 4);
    put_line("V11_W_NULL_BASE", r);

    r = kct_write(1, &o, 17, 0);
    put_line("V12_W_SOFF_GT_CAP", r);

    r = kct_write(1, &o, 10, 7);
    put_line("V13_W_N_GT_ROOM", r);

    /* Flush verdict lines before direct payload write on fd 1 */
    flush_out();

    /* V14: write the 12 read bytes ("HELLO WORLD\n") from soff=2 to fd 1 */
    r = kct_write(1, &o, 2, 12);
    put_line("V14_W_12_AT_2", r);

    /* V15: zero-byte write at soff == cap on valid fd 1 */
    r = kct_write(1, &o, 16, 0);
    put_line("V15_W_ZERO_AT_END", r);

    /* V16: bad fd (-1) with n=4 and n=0 -> both must return kernel -EBADF (-9) */
    r = kct_write(-1, &o, 0, 4);
    put_line("V16A_W_BADFD_N4", r);

    r = kct_write(-1, &o, 0, 0);
    put_line("V16B_W_BADFD_N0", r);

    flush_out();
    return 0;
}
