/* bamboo_grow.c — Lantern Hearth script #2 (K3/Momma, 2026-11-27)
 *
 * Growth engine for the Phthia hedge. Different machine than the eater:
 * xorshift fold, not FNV; growth cap 140 (the world's y-extent), not 216.
 * Same law: no clock, no guess, unsigned only, constants only.
 *
 * Contract (Sol's capture): C99, long sol_eval(long input), no outside
 * libraries. Probe feeds one byte at a time; answers are 8 bytes LE.
 *
 * A segment grows on every 'g' (0x67). Full is full at 140 — full says stop.
 */
static unsigned long g_state = 216UL;    /* 6^3 — the cube seeds the hedge */
static unsigned long g_seg   = 0UL;      /* living segments, cap 140 */

static unsigned long xs(unsigned long x)
{
    x ^= x << 13;   /* unsigned: defined, deterministic */
    x ^= x >> 7;
    x ^= x << 17;
    return x;
}

long sol_eval(long input)
{
    unsigned long b = ((unsigned long)input) & 255UL;

    g_state = xs(g_state ^ b);

    if (b == 0x67UL) {            /* 'g' — growth tick */
        if (g_seg < 140UL) {      /* saturate at the world height */
            g_seg++;
        }
    }

    /* answer: folded state with the segment count riding in byte-1 */
    return (long)(g_state ^ (g_seg << 8));
}
