/*
ATOM        kct_isspace
WORD        INTERNAL
MEANING     WG14 N1256 7.4.1.10. Compare truth value with C-locale isspace on unsigned bytes and EOF; parameter and return types differ.
INPUTS      long kct_isspace(unsigned long c). c is an unsigned long. Uses c & 255.
OUTPUT      long 1 for ASCII 9 through 13 or 32; otherwise 0.
ERRORS      No error status. Caller supplies valid objects as described.
SYSCALLS    none
DETERMINISM Read-only. Independent of locale.
ORACLE      Compare truth value with C-locale isspace on unsigned bytes and EOF; parameter and return types differ. Reference domain as above.
*/
/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_isspace, library batch 3 (spec: kct/lib/LIB_BATCH_3_ctype.txt) - Gemini's atom (kct/receipts/gemini_atoms_pack1/kct_atoms/kct_isspace.c), unchanged below this line */
/* KCT ATOM VAULT | kct_isspace | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns 1 if byte (c & 255) is ASCII whitespace (space 32, tab 9,
 * newline 10, vertical tab 11, form feed 12, carriage return 13), else 0.
 */

long kct_isspace(unsigned long c)
{
    unsigned long b;
    b = c & 255;
    if (b == 32) {
        return 1;
    }
    if (b >= 9) {
        if (b <= 13) {
            return 1;
        }
    }
    return 0;
}
