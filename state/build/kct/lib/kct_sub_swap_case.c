/* O020 swap_case - Opus. Upper case to lower, lower to upper; other bytes unchanged. */
long fn_swap_case(long x)
{
    long b;
    b = x & 255;
    if (b >= 65 && b <= 90) return b + 32;
    if (b >= 97 && b <= 122) return b - 32;
    return b;
}
