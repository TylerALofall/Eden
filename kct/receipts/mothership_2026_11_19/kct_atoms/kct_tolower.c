/* KCT ATOM VAULT | kct_tolower | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * If byte (c & 255) is ASCII 'A'..'Z' (65..90), returns b + 32; else returns b.
 */

unsigned long kct_tolower(unsigned long c)
{
    unsigned long b;
    b = c & 255;
    if (b >= 65) {
        if (b <= 90) {
            return b + 32;
        }
    }
    return b;
}
