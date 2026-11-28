/* NOTE 101 | KCT STAGE 2A probe p14 | an argument is replaced before substitution; next to ## it is not */
#define TWO 2
#define SQ(x) ((x) * (x))
#define CAT(a, b) a ## b
#define ONE 1
#define ONETWO 99
#define XCAT(a, b) CAT(a, b)
#if SQ(TWO) == 4 && CAT(ONE, TWO) == 99 && XCAT(ONE, TWO) == 12
long main() { return 99; }
#else
long main() { return 0; }
#endif
