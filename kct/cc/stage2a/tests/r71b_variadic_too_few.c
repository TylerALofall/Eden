/* NOTE 101 | KCT STAGE 2A refusal r71b | a variadic macro needs more arguments than named parameters (C99 6.10.3p4; GCC accepts it without -pedantic): 71 */
#define V(a, ...) a
#if V(1) == 1
long main() { return 1; }
#endif
