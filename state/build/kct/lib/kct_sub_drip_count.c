/* drip_count.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Trough drip tally: counts 'd' bytes, saturates at 216; echoes count<<8 with fold 27.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    unsigned long b = ((unsigned long)input) & 255UL;
    if (b == 0x64UL) { if (g_n < 216UL) g_n++; }
    return (long)(27UL ^ (g_n << 8));
}
