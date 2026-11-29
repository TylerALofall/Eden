/* fn_sway12.c - Lantern Hearth motion script (K3, 2026-11-28)
 * CShell 15 contract: long fn_<name>(long x), no static, no UL.
 */
long fn_sway12(long x)
{
    unsigned long g_n = 0;
    unsigned long p;
    (void)x;
    g_n = (g_n + 1) % 24;
    p = (g_n < 12) ? g_n : (24 - g_n);
    return (long)(p + 6012);
}
