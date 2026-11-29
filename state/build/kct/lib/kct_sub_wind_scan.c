/* wind_scan.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Weather vane: answers input xor current phase — reads the sky, never guesses it.
 */
static unsigned long g_p = 0UL;
long sol_eval(long input)
{
    unsigned long b = ((unsigned long)input) & 255UL;
    g_p = (g_p + 3UL) % 216UL;
    return (long)(b ^ g_p);
}
