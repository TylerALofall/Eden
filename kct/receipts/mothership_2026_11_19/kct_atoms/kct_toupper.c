/* KCT ATOM VAULT | kct_toupper | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * If byte (c & 255) is ASCII 'a'..'z' (97..122), returns b - 32; else returns b.
 */

unsigned long kct_toupper(unsigned long c)
{
    unsigned long b;
    b = c & 255;
    if (b >= 97) {
        if (b <= 122) {
            return b - 32;
        }
    }
    return b;
}
