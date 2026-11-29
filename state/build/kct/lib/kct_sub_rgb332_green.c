long fn_rgb332_green(long x)
{
    long c;
    c = (x >> 2) & 7;
    return (c << 5) | (c << 2) | (c >> 1);
}
