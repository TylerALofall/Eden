/* KCT ATOM VAULT | kct_u32_mask | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Masks unsigned long x to its low 32 bits without using a 64-bit literal.
 */

unsigned long kct_u32_mask(unsigned long x)
{
    unsigned long m;
    m = 1;
    m = (m << 32) - 1;
    return x & m;
}
