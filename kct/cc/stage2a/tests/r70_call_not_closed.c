/* NOTE 101 | KCT STAGE 2A refusal r70 | a call not closed by the end of the #if line: 70 */
#define F(x) x
#if F(1
long main() { return 1; }
#endif
