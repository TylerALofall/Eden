/* NOTE 101 | KCT STAGE 2A probe p05 | commas inside parentheses stay inside one argument */
#define SECOND(a, b) b
#define THIRD(a, b, c) c
#if SECOND((9, 8), 5) == 5 && THIRD((1, (2, 3)), (4), 6) == 6
long main() { return 56; }
#else
long main() { return 0; }
#endif
