/* fn_bob4.c - Lantern Hearth motion script (K3, 2026-11-28)
 * CShell 15 contract: long fn_<name>(long x), no static, no UL.
 */
long fn_bob4(long x)
{
    unsigned long g_n = 0;
    unsigned long p;
    (void)x;
    g_n = (g_n + 1) % 8;
    p = (g_n < 4) ? g_n : (8 - g_n);
    return (long)(p + 6004);
}
