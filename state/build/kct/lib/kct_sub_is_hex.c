/* O016 is_hex - Opus. 1 for a hex digit 0-9, A-F, a-f; else 0. */
long fn_is_hex(long x)
{
    long b;
    b = x & 255;
    if (b >= 48 && b <= 57) return 1;
    if (b >= 65 && b <= 70) return 1;
    if (b >= 97 && b <= 102) return 1;
    return 0;
}
