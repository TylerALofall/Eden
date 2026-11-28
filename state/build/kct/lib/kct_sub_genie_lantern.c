/* G002 genie_lantern - 3D Item Script (Gemini, Round 1, 2026-11-28)
 * Deterministic lantern glow pulse curve from input byte.
 */
long fn_genie_lantern(long x) {
    long b;
    b = x & 255;
    return ((b * 7) + 42) & 511;
}
