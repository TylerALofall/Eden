/* NOTE 101 | KCT STAGE 2A probe p09 | C99 6.10.3.4 EXAMPLE, made numeric: f(2)(9) is 2+9+g under GCC's model (11); the other reading, 2+f(9), is a syntax error */
#define f(a) a + g
#define g(a) f(a)
#if f(2)(9) == 11
long main() { return 11; }
#else
long main() { return 0; }
#endif
