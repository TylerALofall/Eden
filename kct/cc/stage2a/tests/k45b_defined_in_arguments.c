/* NOTE 101 | KCT STAGE 2A keep k45b | defined carried through a call's arguments reaches the evaluator through replacement (C99 6.10.1p4, undefined): 45. GCC errors too ("operator defined requires an identifier") */
#define HAVE 1
#define IF1(c) ((c) ? 3 : 4)
#if IF1(defined(HAVE)) == 3
long main() { return 3; }
#endif
