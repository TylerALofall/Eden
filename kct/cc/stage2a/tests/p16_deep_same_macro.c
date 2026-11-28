/* NOTE 101 | KCT STAGE 2A probe p16 | the same macro in its own argument (the inner calls are replaced first) */
#define F(x) ((x) + 1)
#if F(F(F(1))) == 4
long main() { return 4; }
#else
long main() { return 0; }
#endif
