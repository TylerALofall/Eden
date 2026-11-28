/* NOTE 101 | KCT STAGE 2A probe p19 | __LINE__ through a function-like macro (this #if is on line 4) */
#define L() __LINE__
#define ID(x) x
#if L() == 4 && ID(__LINE__) == 4
long main() { return 4; }
#else
long main() { return 0; }
#endif
