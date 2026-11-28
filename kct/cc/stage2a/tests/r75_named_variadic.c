/* NOTE 101 | KCT STAGE 2A refusal r75 | a GNU named variadic parameter (args...), not C99: 75 */
#define G(args...) args
#if G(1)
long main() { return 1; }
#endif
