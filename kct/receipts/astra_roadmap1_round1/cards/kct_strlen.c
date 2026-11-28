/*
ATOM        kct_strlen
WORD        INTERNAL
MEANING     WG14 N1256 7.21.6.3. Compare strlen length. Source parameter lacks const.
INPUTS      unsigned long kct_strlen(char *s). s points to a terminated byte string.
OUTPUT      unsigned long count before first zero.
ERRORS      No error status. Caller supplies valid objects as described.
SYSCALLS    none
DETERMINISM Read-only.
ORACLE      Compare strlen length Reference domain as above.
*/
/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_strlen, library batch 2 (spec: kct/lib/LIB_BATCH_2_strings.txt). Written by us in the A-21 subset, built by m2; no include, no call, no syscall. */

/*
 * The number of bytes before the first 0 byte of s.
 */

unsigned long kct_strlen(char *s)
{
    unsigned long n;
    n = 0;
    while (s[n] != 0) {
        n = n + 1;
    }
    return n;
}
