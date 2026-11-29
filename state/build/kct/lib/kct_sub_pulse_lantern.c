/* pulse_lantern.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Lantern phase: cycles a count mod 216 (the cube) — the pulse under the amber light.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    (void)input;
    g_n = (g_n + 1UL) % 216UL;
    return (long)(5040UL + g_n);
}
