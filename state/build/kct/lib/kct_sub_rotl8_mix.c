/* G001 rotl8_mix - Pure KCT C99 Atom (Gemini, Round 1, 2026-11-28)
 * ZERO #include, ZERO heap, ZERO float, 100% deterministic.
 * Computes 8-bit rotate-left-3 XOR (byte * 5) for fast checksum mixing.
 */
long fn_rotl8_mix(long x) {
    long b;
    long r;
    b = x & 255;
    r = ((b << 3) | (b >> 5)) & 255;
    return r ^ (b * 5);
}
