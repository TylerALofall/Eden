/* KCT ATOM VAULT | kct_bool | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Normalizes any unsigned long x to 0 (false) or 1 (true).
 */

unsigned long kct_bool(unsigned long x)
{
    if (x != 0) {
        return 1;
    }
    return 0;
}
