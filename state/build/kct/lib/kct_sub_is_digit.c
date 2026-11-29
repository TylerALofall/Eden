/* O005 is_digit - Opus. 1 for 0-9, else 0. */
long fn_is_digit(long x)
{
    long b;
    b = x & 255;
    if (b >= 48 && b <= 57) return 1;
    return 0;
}
