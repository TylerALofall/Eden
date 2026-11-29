/* worm_count.c — Lantern Hearth garden library (K3/Momma, 2026-11-27)
 * Deterministic C99, no includes, no clock, no guess. sol_eval contract.
 * Compost tally: counts w bytes, saturates at 5040 - Phthia turning waste to soil.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    if (((unsigned long)input & 255UL) == 0x77UL) { if (g_n < 5040UL) g_n++; }
    return (long)(140UL ^ (g_n << 8));
}
