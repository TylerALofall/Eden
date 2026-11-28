/* KCT ATOM VAULT | kct_u64_max | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns UINT64_MAX (0xFFFFFFFFFFFFFFFF) via unsigned underflow (no 64-bit literal).
 */

unsigned long kct_u64_max(void)
{
    unsigned long m;
    m = 0;
    m = m - 1;
    return m;
}
