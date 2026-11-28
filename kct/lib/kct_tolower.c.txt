/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_tolower, library batch 3 (spec: kct/lib/LIB_BATCH_3_ctype.txt) - Gemini's atom (kct/receipts/gemini_atoms_pack1/kct_atoms/kct_tolower.c); one line changed: "return b;" -> "return c;" so EOF comes back as EOF */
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
    return c;
}
