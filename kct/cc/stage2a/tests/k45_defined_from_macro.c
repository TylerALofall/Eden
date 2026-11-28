/* NOTE 101 | KCT STAGE 2A keep k45 | defined made by a macro is still 45 (stage 1 rule, unchanged) */
#define HAVE 1
#define D(x) defined(x)
#if D(HAVE)
long main() { return 1; }
#endif
