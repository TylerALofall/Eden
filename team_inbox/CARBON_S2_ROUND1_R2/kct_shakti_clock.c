/* kct_shakti_clock.c - Shakti S2 heartbeat clock with exact (beat, slot) and side-effect-free non-OK getters */
/* log 753: her slot-2 heartbeat holds the throttle; this file only counts beats and slots */
/* log 800: wall epoch is stored as a passive log stamp only; tick never reads epoch */
/* status codes: 0 = OK (writes out[0]), 1 = NO_FRAME (out[0] untouched), 2 = OVERFLOW (out[0] untouched) */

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

    if (shakti_clock_slot > c63) {
        return 0;
    }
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

int shakti_clock_pos64(unsigned long *out)
{
    unsigned long zero;
    unsigned long one;
    unsigned long c63;
    unsigned long c64;
    unsigned long u64_max;
    unsigned long max_beat;

    if (out == 0) {
        return 2;
    }

    zero = 0;
    one = 1;
    c63 = 63;
    c64 = 64;
    u64_max = zero - one;
    max_beat = u64_max / c64;

    if (shakti_clock_slot > c63) {
        return 2;
    }
    if (shakti_clock_beat > max_beat) {
        return 2;
    }

    out[0] = (shakti_clock_beat * c64) + shakti_clock_slot;
    return 0;
}

int shakti_clock_frame(unsigned long *out)
{
    unsigned long zero;
    unsigned long one;
    unsigned long two;
    unsigned long c32;
    unsigned long c63;
    unsigned long u64_max;
    unsigned long max_beat;

    if (out == 0) {
        return 2;
    }

    zero = 0;
    one = 1;
    two = 2;
    c32 = 32;
    c63 = 63;
    u64_max = zero - one;
    max_beat = u64_max / c32;

    if (shakti_clock_slot > c63) {
        return 2;
    }
    if ((shakti_clock_slot & one) != 0) {
        return 1;
    }
    if (shakti_clock_beat > max_beat) {
        return 2;
    }

    out[0] = (shakti_clock_beat * c32) + (shakti_clock_slot / two);
    return 0;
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

long put_status(int st)
{
    if (st == 0) {
        put_str("OK", 2);
    } else {
        if (st == 1) {
            put_str("NO_FRAME", 8);
        } else {
            put_str("OVERFLOW", 8);
        }
    }
    return 0;
}

long print_tick(unsigned long tnum)
{
    unsigned long p_box[4];
    unsigned long f_box[4];
    int p_st;
    int f_st;

    p_box[0] = 999;
    f_box[0] = 999;
    p_st = shakti_clock_pos64(p_box);
    f_st = shakti_clock_frame(f_box);

    put_char(84);
    put_ulong_dec(tnum);
    put_str(" beat=", 6);
    put_ulong_dec(shakti_clock_beat);
    put_str(" slot=", 6);
    put_ulong_dec(shakti_clock_slot);
    put_str(" position64=", 12);
    if (p_st == 0) {
        put_ulong_dec(p_box[0]);
    } else {
        put_str("overflow", 8);
    }
    put_str(" frame=", 7);
    if (f_st == 0) {
        put_ulong_dec(f_box[0]);
    } else {
        if (f_st == 1) {
            put_str("none", 4);
        } else {
            put_str("overflow", 8);
        }
    }
    put_char(10);
    return 0;
}

long run_case(unsigned long cid, long tick_mode)
{
    unsigned long p_box[4];
    unsigned long f_box[4];
    int p_st;
    int f_st;

    p_box[0] = 999;
    f_box[0] = 999;

    p_st = shakti_clock_pos64(p_box);
    f_st = shakti_clock_frame(f_box);

    put_char(67);
    put_ulong_dec(cid);
    put_str(" tick=", 6);
    if (tick_mode == 2) {
        put_str("set", 3);
    } else {
        if (tick_mode == 1) {
            put_char(49);
        } else {
            put_char(48);
        }
    }
    put_str(" beat=", 6);
    put_ulong_dec(shakti_clock_beat);
    put_str(" slot=", 6);
    put_ulong_dec(shakti_clock_slot);
    put_str(" pos_st=", 8);
    put_status(p_st);
    put_str(" pos_val=", 9);
    put_ulong_dec(p_box[0]);
    put_str(" frm_st=", 8);
    put_status(f_st);
    put_str(" frm_val=", 9);
    put_ulong_dec(f_box[0]);
    put_char(10);
    return 0;
}

int main()
{
    unsigned long t;
    unsigned long zero;
    unsigned long one;
    unsigned long c32;
    unsigned long c62;
    unsigned long c63;
    unsigned long c64;
    unsigned long c128;
    unsigned long u64_max;
    int ok;

    zero = 0;
    one = 1;
    c32 = 32;
    c62 = 62;
    c63 = 63;
    c64 = 64;
    c128 = 128;
    u64_max = zero - one;

    /* Check 1: Original 7 S2 proof lines */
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

    /* Check 2: 13 boundary cases (caller starts with 999 before every call) */
    shakti_clock_reset();
    run_case(1, 2);

    ok = shakti_clock_tick();
    run_case(2, ok);

    ok = shakti_clock_tick();
    run_case(3, ok);

    shakti_clock_beat = 0;
    shakti_clock_slot = c63;
    ok = shakti_clock_tick();
    run_case(4, ok);

    shakti_clock_beat = u64_max / c64;
    shakti_clock_slot = c62;
    run_case(5, 2);

    ok = shakti_clock_tick();
    run_case(6, ok);

    ok = shakti_clock_tick();
    run_case(7, ok);

    shakti_clock_beat = u64_max / c32;
    shakti_clock_slot = c62;
    run_case(8, 2);

    ok = shakti_clock_tick();
    run_case(9, ok);

    ok = shakti_clock_tick();
    run_case(10, ok);

    shakti_clock_stamp(12345);
    shakti_clock_beat = u64_max;
    shakti_clock_slot = c62;
    run_case(11, 2);

    ok = shakti_clock_tick();
    run_case(12, ok);

    ok = shakti_clock_tick();
    run_case(13, ok);

    return 0;
}