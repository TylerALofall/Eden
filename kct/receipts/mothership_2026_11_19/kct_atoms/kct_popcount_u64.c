/* KCT ATOM VAULT | kct_popcount_u64 | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Counts 1-bits in 64-bit unsigned integer x (Kernighan loop, zero libgcc calls).
 */

unsigned long kct_popcount_u64(unsigned long x)
{
    unsigned long n;
    n = 0;
    while (x != 0) {
        x = x & (x - 1);
        n = n + 1;
    }
    return n;
}
