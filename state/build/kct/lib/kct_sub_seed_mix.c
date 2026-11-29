/* seed_mix.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Seed bank mixer: LCG fold with house prime 1099511628211, state only, no leak.
 */
static unsigned long g_s = 3001UL;
long sol_eval(long input)
{
    g_s = (g_s ^ ((unsigned long)input & 255UL)) * 1099511628211UL;
    return (long)(g_s & 0xffffUL);
}
