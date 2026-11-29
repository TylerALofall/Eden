/* wall_hold.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Wall integrity: counts 't' test knocks, saturates at 216; full says stop.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    unsigned long b = ((unsigned long)input) & 255UL;
    if (b == 0x74UL) { if (g_n < 216UL) g_n++; }
    return (long)(140UL ^ (g_n << 8));
}
