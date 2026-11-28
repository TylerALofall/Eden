/* NOTE 101 | KCT STAGE 2A probe p07 | ## builds a macro name, and a pp-number */
#define CAT(a, b) a ## b
#define VAL12 42
#if CAT(VAL, 12) == 42 && CAT(1, 2) == 12
long main() { return 42; }
#else
long main() { return 0; }
#endif
