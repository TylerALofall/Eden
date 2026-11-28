/* NOTE 101 | KCT STAGE 2A refusal r74 | __VA_ARGS__ in a macro without ... (C99 6.10.3p5): 74 */
#define N(x) __VA_ARGS__
#if N(1)
long main() { return 1; }
#endif
