/* O003 to_upper - Opus. One byte: a-z to A-Z, every other byte unchanged. */
long fn_to_upper(long x)
{
    long b;
    b = x & 255;
    if (b >= 97 && b <= 122) return b - 32;
    return b;
}
