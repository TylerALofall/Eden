/* NOTE 101 | KCT STAGE 2A refusal r76 | a parameter named twice (C99 6.10.3p6): 76 */
#define D(a, a) a
#if D(1, 2)
long main() { return 1; }
#endif
