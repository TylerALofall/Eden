/* O029 next_pow2 - Opus. The smallest power of two at or above the byte's value (0 gives 1). */
long fn_next_pow2(long x)
{
    long b;
    long p;
    b = x & 255;
    p = 1;
    while (p < b) p = p * 2;
    return p;
}
