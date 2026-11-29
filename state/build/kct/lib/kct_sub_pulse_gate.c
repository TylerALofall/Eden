/* pulse_gate.c — Lantern Hearth shared library (K3/Momma, 2026-11-27)
 * Deterministic, C99, no includes, no clock, no guess. sol_eval contract.
 * Gate metronome: alternates 0/1 each call — the door's own heartbeat.
 */
static unsigned long g_n = 0UL;
long sol_eval(long input)
{
    (void)input;
    g_n ^= 1UL;
    return (long)(g_n + (0UL << 8));
}
