/* O007 is_space - Opus. 1 for space, tab, newline, vertical tab, form feed, carriage return; else 0. */
long fn_is_space(long x)
{
    long b;
    b = x & 255;
    if (b == 32) return 1;
    if (b >= 9 && b <= 13) return 1;
    return 0;
}
