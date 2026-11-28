/* NOTE 101 | KCT STAGE 2A refusal r72 | # in a function-like body not followed by a parameter (C99 6.10.3.2p1): 72 */
#define S(x) # y
#if S(1)
long main() { return 1; }
#endif
