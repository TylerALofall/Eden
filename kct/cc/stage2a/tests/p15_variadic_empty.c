/* NOTE 101 | KCT STAGE 2A probe p15 | __VA_ARGS__ with nothing in it, and with a comma-free one */
#define V(...) 5 __VA_ARGS__
#define W(a, ...) a __VA_ARGS__
#if V() == 5 && V(+ 1) == 6 && W(2, * 3) == 6
long main() { return 56; }
#else
long main() { return 0; }
#endif
