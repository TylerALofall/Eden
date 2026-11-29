/* petal_pulse.c — Lantern Hearth garden library (K3/Momma, 2026-11-27)
 * Deterministic C99, no includes, no clock, no guess. sol_eval contract.
 * Petal pulse: blooms on b bytes, phase = count mod 8 - the garden breathing.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    if (((unsigned long)input & 255UL) == 0x62UL) { if (g_n < 216UL) g_n++; }
    return (long)(g_n % 8UL);
}
