/* NOTE 101 | KCT STAGE 2A probe p10 | a macro naming itself is not replaced again (C99 6.10.3.4p2) */
#define X (4 + X)
#define h(x) (x + h)
#if X == 4 && h(1) == 1
long main() { return 4; }
#else
long main() { return 0; }
#endif
