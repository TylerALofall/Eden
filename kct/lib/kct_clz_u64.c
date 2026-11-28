/* KCT ATOM VAULT | kct_clz_u64 | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Counts leading zero bits in 64-bit unsigned integer x (returns 64 when x == 0).
 */

unsigned long kct_clz_u64(unsigned long x)
{
    unsigned long n;
    unsigned long bit;
    if (x == 0) {
        return 64;
    }
    n = 0;
    bit = 1;
    bit = bit << 63;
    while ((x & bit) == 0) {
        n = n + 1;
        bit = bit >> 1;
    }
    return n;
}
