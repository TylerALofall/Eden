/* sun_track.c — Lantern Hearth garden library (K3/Momma, 2026-11-27)
 * Deterministic C99, no includes, no clock, no guess. sol_eval contract.
 * Sunflower tracker: triangular wave 0..216 over 48 calls - the day drawn as a number.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    unsigned long p;
    (void)input;
    g_n = (g_n + 1UL) % 48UL;
    p = (g_n < 24UL) ? g_n : (48UL - g_n);
    return (long)(p * 9UL);
}
