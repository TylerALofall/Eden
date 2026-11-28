/* NOTE 101 | KCT STAGE 2A refusal r75c | __VA_OPT__ (C2x), not C99: 75 */
#define VO(...) 1 __VA_OPT__(+ 1)
#if VO(2)
long main() { return 1; }
#endif
