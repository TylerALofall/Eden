/*
ATOM        kct_strncmp
WORD        INTERNAL
MEANING     WG14 N1256 7.21.4.4. Compare sign with strncmp. Both source parameters lack const.
INPUTS      int kct_strncmp(char *a, char *b, unsigned long n). Each input readable to its first zero or for n bytes.
OUTPUT      int difference at first differing unsigned byte within n, or zero.
ERRORS      No error status. Caller supplies valid objects as described.
SYSCALLS    none
DETERMINISM Read-only.
ORACLE      Compare sign with strncmp Reference domain as above.
*/
/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_strncmp, library batch 2 (spec: kct/lib/LIB_BATCH_2_strings.txt). Written by us in the A-21 subset, built by m2; no include, no call, no syscall. */

/*
 * kct_strcmp limited to the first n bytes: compares a and b as unsigned
 * bytes until they differ, both end, or n bytes are compared. 0 when
 * n == 0.
 */

int kct_strncmp(char *a, char *b, unsigned long n)
{
    unsigned long i;
    i = 0;
    while (i < n) {
        if (a[i] != b[i]) {
            return a[i] - b[i];
        }
        if (a[i] == 0) {
            return 0;
        }
        i = i + 1;
    }
    return 0;
}
