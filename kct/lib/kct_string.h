/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | forward header kct_string.h: what an include of string.h forwards to (spec: kct/lib/LIB_FORWARD_1.txt; table: kct/lib/KCT_HEADERS.txt). Declarations only - no # line, no code; the definitions are the .c files named on its OURS line. */

void *kct_memset(void *dst, int c, unsigned long n);
void *kct_memcpy(void *dst, void *src, unsigned long n);
void *kct_memmove(void *dst, void *src, unsigned long n);
int kct_memcmp(void *a, void *b, unsigned long n);
unsigned long kct_strlen(char *s);
int kct_strcmp(char *a, char *b);
char *kct_strchr(char *s, int c);
int kct_strncmp(char *a, char *b, unsigned long n);
