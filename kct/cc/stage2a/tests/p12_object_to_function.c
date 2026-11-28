/* NOTE 101 | KCT STAGE 2A probe p12 | an object-like macro that names a function-like one; the call's ( comes from the line */
#define PLUS_ONE(x) ((x) + 1)
#define P PLUS_ONE
#define F(x) x
#define CALL F (5)
#if P(41) == 42 && CALL == 5
long main() { return 42; }
#else
long main() { return 0; }
#endif
