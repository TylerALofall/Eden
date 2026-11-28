/* NOTE 101 | KCT STAGE 2A probe p18 | a dropped argument may hold anything a call may hold, even a # stringify call */
#define S(x) #x
#define DROP(a) 7
#if DROP(S(abc)) == 7 && DROP() == 7
long main() { return 7; }
#else
long main() { return 0; }
#endif
