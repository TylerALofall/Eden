/* KCT ATOM VAULT | forward header kct_stdio.h: what an include of stdio.h forwards to. Declarations only - no # line, no code; zero-heap bounded byte-stream replacement for fgetc/ungetc/fputc. */

long kct_bgetc(char *buf, unsigned long *meta);
long kct_bpeek(char *buf, unsigned long *meta);
long kct_bputc(char *buf, unsigned long *meta, unsigned long ch);
