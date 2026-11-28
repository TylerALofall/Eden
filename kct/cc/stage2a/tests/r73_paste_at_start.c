/* NOTE 101 | KCT STAGE 2A refusal r73 | ## at the start of a replacement list (C99 6.10.3.3p1): 73 */
#define P(x) ## x
#if P(1)
long main() { return 1; }
#endif
