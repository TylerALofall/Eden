/* O015 is_upper - Opus. 1 for A-Z, else 0. */
long fn_is_upper(long x)
{
    long b;
    b = x & 255;
    if (b >= 65 && b <= 90) return 1;
    return 0;
}
