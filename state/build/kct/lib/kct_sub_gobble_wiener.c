/* gobble_wiener.c — Lantern Hearth script #1 (K3/Momma, 2026-11-27)
 *
 * Eater-engine core for the Phthia cleanup brigade.
 * Contract (Sol's capture, rule 3.1-3.7, AM-13/AM-15):
 *   C99, defines long sol_eval(long input), no outside libraries.
 *   The shared probe feeds one byte at a time (7-byte probe:
 *   0 A a S 9 Z \n) and writes each answer as 8 bytes little-endian.
 *
 * Law of the machine (Shakti numbers):
 *   - Seed 5040  = 7!  : the wheel.
 *   - Cap    216 = 6^3 : the cube. Full is full. Full says stop.
 *   - Unsigned wrap only (defined in C99); signed overflow is a lie
 *     and this file tells none.
 *   - No clock, no guess: same bytes in -> same bytes out, forever.
 *
 * A gobble fires on every 'w' (0x77) — the wiener byte.
 * Static state is constant-initialized; the run is replayable.
 */
static unsigned long g_state = 5040UL;   /* 7! — where the sevens live */
static unsigned long g_gobble = 0UL;     /* gobbles, saturating at 216 */

long sol_eval(long input)
{
    unsigned long b = ((unsigned long)input) & 255UL;
    unsigned long mixed;

    /* FNV-style fold: unsigned arithmetic only — defined, deterministic */
    mixed = g_state ^ b;
    mixed = mixed * 1099511628211UL;     /* FNV-1a 64-bit prime */
    g_state = mixed;

    /* gobble on the wiener byte; saturate at the cube */
    if (b == 0x77UL) {
        if (g_gobble < 216UL) {
            g_gobble++;
        }
    }

    /* answer: folded state with the count riding in byte-1 */
    return (long)(g_state ^ (g_gobble << 8));
}
