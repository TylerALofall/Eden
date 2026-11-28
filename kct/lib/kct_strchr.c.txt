/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | block kct_strchr, library batch 2 (spec: kct/lib/LIB_BATCH_2_strings.txt). Written by us in the A-21 subset, built by m2; no include, no call, no syscall. */

/*
 * The address of the first byte of s equal to (c & 255), the terminator
 * included - so c == 0 finds the terminator. 0 if the byte is absent.
 */

char *kct_strchr(char *s, int c)
{
    unsigned long i;
    unsigned long ch;
    ch = c & 255;
    i = 0;
    while (s[i] != ch) {
        if (s[i] == 0) {
            return 0;
        }
        i = i + 1;
    }
    return s + i;
}
