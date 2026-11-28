/* NOTE 101 | KCT STAGE 2A probe p04 | calls inside arguments: (1+2)*(3+4) */
#define ADD(a, b) ((a) + (b))
#define MUL(a, b) ((a) * (b))
#if MUL(ADD(1, 2), ADD(3, 4)) == 21
long main() { return 21; }
#else
long main() { return 0; }
#endif
