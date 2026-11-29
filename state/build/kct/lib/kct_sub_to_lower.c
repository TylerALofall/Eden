/* O004 to_lower - Opus. One byte: A-Z to a-z, every other byte unchanged. */
long fn_to_lower(long x)
{
    long b;
    b = x & 255;
    if (b >= 65 && b <= 90) return b + 32;
    return b;
}
