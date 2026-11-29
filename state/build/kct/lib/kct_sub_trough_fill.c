/* trough_fill.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Feed trough: counts 'f' fills, saturates at 5040; the flock eats on schedule.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    unsigned long b = ((unsigned long)input) & 255UL;
    if (b == 0x66UL) { if (g_n < 5040UL) g_n++; }
    return (long)(5040UL ^ (g_n << 4));
}
