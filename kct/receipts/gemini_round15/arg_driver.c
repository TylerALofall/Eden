/*
DRIVER      arg_driver.c (ROUND 15, Part A - Gemini)
PURPOSE     Self-test bench for kct_argc and kct_arg against Astra_R14_Argument_Contract.txt.
            Runs Astra's acceptance table from main and 3 calls deep (main -> a -> b -> c),
            reverse order, priority checks (-4103/-4104/-4105), 0x80 0xff displaced check,
            and verifies cap + guard bytes (0xA5) are preserved.
*/

long sys_write(long fd, char *buf, long n);

struct kct_obj {
    char *base;
    unsigned long cap;
};

long kct_argc(void);
long kct_arg(long i, struct kct_obj *dst);

char outb[4096];
long outn;

void put_c(long c)
{
    if (outn < 4096) {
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

void put_hex1(unsigned long v)
{
    if (v < 10) {
        put_c(48 + (long)v);
    } else {
        put_c(97 + (long)(v - 10));
    }
}

void put_hex2(unsigned long b)
{
    put_hex1((b >> 4) & 15);
    put_hex1(b & 15);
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

void fill_a5(char *p, unsigned long n)
{
    unsigned long i;
    i = 0;
    while (i < n) {
        p[i] = (char)165;
        i = i + 1;
    }
}

void run_one(char *tag, long idx, unsigned long cap, long disp)
{
    char raw[20];
    struct kct_obj o;
    struct kct_obj *dp;
    long r;
    unsigned long i;

    fill_a5(raw, 20);
    if (disp == -1) {
        dp = 0;
    } else if (disp == -2) {
        o.base = 0;
        o.cap = cap;
        dp = &o;
    } else {
        o.base = raw + 1 + disp;
        o.cap = cap;
        dp = &o;
    }

    r = kct_arg(idx, dp);
    put_s(tag);
    put_s(" ret="); put_num(r);
    put_s(" buf=");
    i = 0;
    while (i < 16) {
        put_hex2((unsigned long)(raw[i] & 255));
        i = i + 1;
    }
    put_c(10);
}

void run_suite(char *pfx)
{
    long ac;
    ac = kct_argc();
    put_s(pfx); put_s(" argc="); put_num(ac); put_c(10);

    if (ac == 3) {
        /* Reverse-order pass + all table rows + priority checks */
        run_one(pfx, 3,  0,  0);    /* -4104 (i >= argc, cap 0) */
        run_one(pfx, -1, 12, 0);    /* -4104 (i < 0) */
        run_one(pfx, 1,  0,  0);    /* -4105 (cap 0) */
        run_one(pfx, 2,  9,  0);    /* -4105 (9 < 10) */
        run_one(pfx, 2,  12, 0);    /* 9 + 2 A5 preserved */
        run_one(pfx, 2,  10, 0);    /* 9 exact */
        run_one(pfx, 1,  1,  0);    /* 0 (empty arg, 1 NUL byte) */
        run_one(pfx, 0,  6,  0);    /* 5 ("probe") */
        run_one(pfx, -1, 0,  -1);   /* -4103 (NULL dst before i=-1) */
        run_one(pfx, 3,  0,  -2);   /* -4103 (NULL base before i=argc) */
        run_one(pfx, -1, 0,  0);    /* -4104 (valid dst, i=-1, cap=0) */
    } else if (ac == 1) {
        run_one(pfx, 0, 6, 0);
        run_one(pfx, 1, 6, 0);      /* -4104 */
    } else if (ac == 2) {
        run_one(pfx, 1, 3, 1);      /* displaced by 1 extra byte -> 80 ff 00 */
    }
}

void depth_c(void) { run_suite("DEEP3"); }
void depth_b(void) { depth_c(); }
void depth_a(void) { depth_b(); }

long main(void)
{
    outn = 0;
    run_suite("MAIN");
    depth_a();
    sys_write(1, outb, outn);
    return 0;
}
