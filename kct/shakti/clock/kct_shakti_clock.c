/* kct_shakti_clock.c - Shakti S2 heartbeat counter from Drawing 1 and Chart 6 */
/* log 753: her slot-2 heartbeat holds the throttle; this file only counts beats and slots */
/* log 800: wall epoch is stored as a passive log stamp only; tick never reads epoch */

long sys_write(long fd, char *buf, long n);

unsigned long shakti_clock_beat;
unsigned long shakti_clock_slot;
unsigned long shakti_clock_epoch;

long shakti_clock_reset()
{
    shakti_clock_beat = 0;
    shakti_clock_slot = 0;
    shakti_clock_epoch = 0;
    return 0;
}

long shakti_clock_stamp(unsigned long epoch)
{
    shakti_clock_epoch = epoch;
    return 0;
}

int shakti_clock_tick()
{
    unsigned long zero;
    unsigned long one;
    unsigned long c63;
    unsigned long u64_max;

    zero = 0;
    one = 1;
    c63 = 63;
    u64_max = zero - one;

    if (shakti_clock_slot == c63) {
        if (shakti_clock_beat == u64_max) {
            return 0;
        }
        shakti_clock_slot = 0;
        shakti_clock_beat = shakti_clock_beat + one;
        return 1;
    }

    shakti_clock_slot = shakti_clock_slot + one;
    return 1;
}

unsigned long shakti_clock_pos64()
{
    unsigned long c64;

    c64 = 64;
    return (shakti_clock_beat * c64) + shakti_clock_slot;
}

int shakti_clock_frame_due()
{
    unsigned long one;

    one = 1;
    if ((shakti_clock_slot & one) == 0) {
        return 1;
    }
    return 0;
}

unsigned long shakti_clock_frame()
{
    unsigned long c32;
    unsigned long two;

    c32 = 32;
    two = 2;
    return (shakti_clock_beat * c32) + (shakti_clock_slot / two);
}

long put_char(long c)
{
    char buf[4];
    buf[0] = c;
    sys_write(1, buf, 1);
    return 0;
}

long put_str(char *s, long len)
{
    sys_write(1, s, len);
    return 0;
}

long put_ulong_dec(unsigned long v)
{
    char rev[24];
    char out[24];
    unsigned long zero;
    unsigned long one;
    unsigned long ten;
    unsigned long n;
    unsigned long i;
    unsigned long rem;

    zero = 0;
    one = 1;
    ten = 10;
    if (v == zero) {
        put_char(48);
        return 0;
    }
    n = 0;
    while (v > zero) {
        rem = v % ten;
        rev[n] = 48 + rem;
        v = v / ten;
        n = n + 1;
    }
    i = 0;
    while (i < n) {
        out[i] = rev[(n - one) - i];
        i = i + 1;
    }
    sys_write(1, out, n);
    return 0;
}

long print_tick(unsigned long tnum)
{
    put_char(84);
    put_ulong_dec(tnum);
    put_str(" beat=", 6);
    put_ulong_dec(shakti_clock_beat);
    put_str(" slot=", 6);
    put_ulong_dec(shakti_clock_slot);
    put_str(" position64=", 12);
    put_ulong_dec(shakti_clock_pos64());
    put_str(" frame=", 7);
    if (shakti_clock_frame_due() == 1) {
        put_ulong_dec(shakti_clock_frame());
    } else {
        put_str("none", 4);
    }
    put_char(10);
    return 0;
}

int main()
{
    unsigned long t;
    unsigned long zero;
    unsigned long one;
    unsigned long c63;
    unsigned long c128;
    unsigned long u64_max;
    int ok;

    zero = 0;
    one = 1;
    c63 = 63;
    c128 = 128;
    u64_max = zero - one;

    shakti_clock_reset();
    t = 0;

    t = t + 1;
    shakti_clock_tick();
    print_tick(t);

    t = t + 1;
    shakti_clock_tick();
    print_tick(t);

    while (t < c63) {
        t = t + 1;
        shakti_clock_tick();
    }
    print_tick(t);

    t = t + 1;
    shakti_clock_tick();
    print_tick(t);

    t = t + 1;
    shakti_clock_tick();
    print_tick(t);

    shakti_clock_stamp(12345);
    while (t < c128) {
        t = t + 1;
        shakti_clock_tick();
    }
    print_tick(t);

    shakti_clock_beat = u64_max;
    shakti_clock_slot = c63;
    ok = shakti_clock_tick();
    if (ok == 0) {
        put_str("TMAX refused beat=", 18);
    } else {
        put_str("TMAX ok beat=", 13);
    }
    put_ulong_dec(shakti_clock_beat);
    put_str(" slot=", 6);
    put_ulong_dec(shakti_clock_slot);
    put_char(10);

    return 0;
}
