/* NOTE 101 | KCT STAGE 2A probe p20 | defined is taken on the line itself, beside a call */
#define HAVE 1
#define IF1(c) ((c) ? 3 : 4)
#if defined HAVE && IF1(1) == 3 && !defined(NOT_THERE) && IF1(0) == 4
long main() { return 34; }
#else
long main() { return 0; }
#endif
