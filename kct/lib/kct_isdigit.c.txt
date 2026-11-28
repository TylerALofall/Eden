/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_isdigit, library batch 3 (spec: kct/lib/LIB_BATCH_3_ctype.txt) - Gemini's atom (kct/receipts/gemini_atoms_pack1/kct_atoms/kct_isdigit.c), unchanged below this line */
/* KCT ATOM VAULT | kct_isdigit | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns 1 if byte (c & 255) is ASCII decimal digit '0'..'9' (48..57), else 0.
 */

long kct_isdigit(unsigned long c)
{
    unsigned long b;
    b = c & 255;
    if (b >= 48) {
        if (b <= 57) {
            return 1;
        }
    }
    return 0;
}
