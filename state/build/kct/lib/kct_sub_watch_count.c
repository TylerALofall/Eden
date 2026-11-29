/* watch_count.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Watch post tally: counts every beat, saturates at 5040 (the wheel).
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    (void)input;
    if (g_n < 5040UL) g_n++;
    return (long)(216UL ^ (g_n << 8));
}
