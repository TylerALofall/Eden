/* nest_rest.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Perch rest counter: counts quiet bytes (0x00), saturates at 140; rest is work too.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    if (((unsigned long)input & 255UL) == 0UL) { if (g_n < 140UL) g_n++; }
    return (long)(216UL ^ g_n);
}
