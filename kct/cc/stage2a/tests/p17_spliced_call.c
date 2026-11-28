/* NOTE 101 | KCT STAGE 2A probe p17 | a call cut by backslash-newline is one #if line (C99 phase 2) */
#define ADD3(a, b, c) ((a) + (b) + (c))
#if ADD3(1, \
         2, \
         3) == 6
long main() { return 6; }
#else
long main() { return 0; }
#endif
