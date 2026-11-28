/* NOTE 101 | KCT STAGE 2A probe p13 | a function-like name with no ( after it is not a call: an identifier, 0 */
#define F(x) 1
#if F
long main() { return 1; }
#elif F + 3 == 3
long main() { return 3; }
#else
long main() { return 0; }
#endif
