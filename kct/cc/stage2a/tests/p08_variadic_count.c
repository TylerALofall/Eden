/* NOTE 101 | KCT STAGE 2A probe p08 | the argument-counting idiom: __VA_ARGS__ carries its commas */
#define NARGS_(_1, _2, _3, _4, _5, N, ...) N
#define NARGS(...) NARGS_(__VA_ARGS__, 5, 4, 3, 2, 1, 0)
#if NARGS(x, y, z) == 3 && NARGS(q) == 1 && NARGS(a, b, c, d, e) == 5
long main() { return 35; }
#else
long main() { return 0; }
#endif
