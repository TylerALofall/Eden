/* KCT ATOM VAULT | forward header kct_stdlib.h: what an include of stdlib.h forwards to. Declarations only - no # line, no code; zero-heap integer parse and abs atoms. */

long kct_parse_u64(char *s, unsigned long *out);
unsigned long kct_abs(long x);
