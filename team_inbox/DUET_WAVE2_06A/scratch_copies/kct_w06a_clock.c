/* kct_shakti_clock.c - Shakti S2 heartbeat clock with exact (beat, slot) and side-effect-free non-OK getters */
/* log 753: her slot-2 heartbeat holds the throttle; this file only counts beats and slots */
/* log 800: wall epoch is stored as a passive log stamp only; tick never reads epoch */
/* status codes: 0 = OK (writes out[0]), 1 = NO_FRAME (out[0] untouched), 2 = OVERFLOW (out[0] untouched) */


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

