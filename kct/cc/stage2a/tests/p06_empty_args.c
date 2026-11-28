/* NOTE 101 | KCT STAGE 2A probe p06 | an empty argument, and a macro with no parameters */
#define E(x) x 7
#define Z() 3
#if E() == 7 && Z() == 3 && Z( ) == 3
long main() { return 73; }
#else
long main() { return 0; }
#endif
