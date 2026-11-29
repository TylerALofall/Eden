long fn_rgb332_red(long x)
{
    long c;
    c = (x >> 5) & 7;
    return (c << 5) | (c << 2) | (c >> 1);
}
