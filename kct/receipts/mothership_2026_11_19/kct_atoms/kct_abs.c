/* KCT ATOM VAULT | kct_abs | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns absolute value of x as unsigned long (handles INT64_MIN without UB).
 */

unsigned long kct_abs(long x)
{
    unsigned long u;
    if (x < 0) {
        u = 0;
        u = u - (unsigned long)x;
        return u;
    }
    return (unsigned long)x;
}
