/* NOTE 101 | KCT STAGE 2A refusal r71 | two parameters, one argument (C99 6.10.3p4): 71 */
#define F(a, b) a
#if F(1) == 1
long main() { return 1; }
#endif
