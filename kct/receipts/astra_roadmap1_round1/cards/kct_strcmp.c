/*
ATOM        kct_strcmp
WORD        INTERNAL
MEANING     WG14 N1256 7.21.4.2. Compare sign with strcmp. Both source parameters lack const.
INPUTS      int kct_strcmp(char *a, char *b). a and b point to terminated byte strings.
OUTPUT      int difference of first differing unsigned bytes, or zero.
ERRORS      No error status. Caller supplies valid objects as described.
SYSCALLS    none
DETERMINISM Read-only.
ORACLE      Compare sign with strcmp Reference domain as above.
*/
/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_strcmp, library batch 2 (spec: kct/lib/LIB_BATCH_2_strings.txt). Written by us in the A-21 subset, built by m2; no include, no call, no syscall. */

/*
 * Compares a and b as unsigned bytes from index 0 until they differ or
 * both end. Returns 0 if equal; otherwise a[i] - b[i] at the first
 * difference (-255 to 255; a terminator counts as the byte 0). Never
 * reads past the first 0 of either string.
 */

int kct_strcmp(char *a, char *b)
{
    unsigned long i;
    i = 0;
    while (a[i] == b[i]) {
        if (a[i] == 0) {
            return 0;
        }
        i = i + 1;
    }
    return a[i] - b[i];
}
