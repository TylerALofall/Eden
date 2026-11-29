/* beacon_pulse.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Beacon square wave: flips every 8 calls — slow lighthouse, house period.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    (void)input;
    g_n = (g_n + 1UL) % 16UL;
    return (long)((g_n < 8UL) ? 1L : 0L);
}
