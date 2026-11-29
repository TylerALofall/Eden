/* O013 hex_lo - Opus. The byte's low four bits as a lower-case hex character (0-9, a-f). */
long fn_hex_lo(long x)
{
    long n;
    n = x & 15;
    if (n < 10) return 48 + n;
    return 87 + n;
}
