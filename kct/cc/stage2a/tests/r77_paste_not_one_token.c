/* NOTE 101 | KCT STAGE 2A refusal r77 | + pasted to - is not one token (C99 6.10.3.3p3): 77 */
#define BP(a, b) a ## b
#if BP(+, -) 1
long main() { return 1; }
#endif
