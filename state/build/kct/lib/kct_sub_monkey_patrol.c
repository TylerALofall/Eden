/* monkey_patrol.c — Lantern Hearth script #3 (K3/Momma, 2026-11-27)
 *
 * Perimeter patrol math for the swift-feet guard. Coprime strides on the
 * Lantern Hearth window (52 x 50): +5 in x, +3 in y — gcd(5,52)=1 and
 * gcd(3,50)=1, so the patrol covers every post before repeating.
 * Third engine in the brigade: direct position packing, no mixer at all.
 *
 * Contract (Sol's capture): C99, long sol_eval(long input), no outside
 * libraries. Probe feeds one byte at a time; answers are 8 bytes LE.
 *
 * Every non-zero byte is a patrol step. Position packs x in byte-0, y in
 * byte-1; byte-2 carries the step count (saturating at 5040, the wheel).
 */
static unsigned long g_x    = 106UL;     /* plot left edge   */
static unsigned long g_y    = 78UL;      /* plot bottom edge */
static unsigned long g_step = 0UL;

long sol_eval(long input)
{
    unsigned long b = ((unsigned long)input) & 255UL;

    if (b != 0UL) {
        g_x = (g_x + 5UL) % 52UL;        /* Lantern Hearth width  */
        g_y = (g_y + 3UL) % 50UL;        /* Lantern Hearth height */
        if (g_step < 5040UL) {           /* saturate at the wheel */
            g_step++;
        }
    }

    /* answer: x | y<<8 | step<<16 — the patrol report, no guessing */
    return (long)(g_x | (g_y << 8) | (g_step << 16));
}
