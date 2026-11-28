/* NOTE 101 | KCT STAGE 2A probe p11 | painting survives argument substitution: id(AA) is 10 + AA with the inner AA painted (10); without painting it would be 20 */
#define id(x) x
#define AA 10 + AA
#if id(AA) == 10
long main() { return 10; }
#else
long main() { return 20; }
#endif
