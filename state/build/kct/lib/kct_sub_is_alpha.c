/* O006 is_alpha - Opus. 1 for A-Z or a-z, else 0. */
long fn_is_alpha(long x)
{
    long b;
    b = x & 255;
    if (b >= 65 && b <= 90) return 1;
    if (b >= 97 && b <= 122) return 1;
    return 0;
}
