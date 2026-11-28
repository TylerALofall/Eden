/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | forward header kct_ctype.h: what an include of ctype.h forwards to (spec: kct/lib/LIB_FORWARD_1.txt; table: kct/lib/KCT_HEADERS.txt). Declarations only - no # line, no code; the definitions are the .c files named on its OURS line. */

long kct_isspace(unsigned long c);
long kct_isdigit(unsigned long c);
unsigned long kct_tolower(unsigned long c);
unsigned long kct_toupper(unsigned long c);
