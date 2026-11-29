/* soil_probe.c — Lantern Hearth garden library (K3/Momma, 2026-11-27)
 * Deterministic C99, no includes, no clock, no guess. sol_eval contract.
 * Soil probe: answers (input & 15) xor count; reads the ground, saturates at 216.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    unsigned long b = ((unsigned long)input) & 15UL;
    if (g_n < 216UL) g_n++;
    return (long)(b ^ g_n);
}
