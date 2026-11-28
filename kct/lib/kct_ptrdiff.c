/* KCT ATOM VAULT | kct_ptrdiff | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns unsigned byte distance (hi - lo) using unsigned long casts so m2
 * never emits signed pointer comparisons on high-half kernel addresses.
 * Returns 0 if hi <= lo.
 */

unsigned long kct_ptrdiff(char *hi, char *lo)
{
    unsigned long a;
    unsigned long b;
    a = (unsigned long)hi;
    b = (unsigned long)lo;
    if (a <= b) {
        return 0;
    }
    return a - b;
}
