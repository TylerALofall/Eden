#define A 1
#undef B
#if 0
long f1() { return 9; }
#elif A
long f1() { return 1; }
#else
long f1() { return 2; }
#endif
#ifdef A
long f2() { return 1; }
#endif
#ifndef B
long f3() { return 1; }
#else
long f3() { return 0; }
#endif
#if defined(A) && !defined B && defined A
long f4() { return 1; }
#endif
#if 1
# if 0
long f5() { return 0; }
# else
long f5() { return 5; }
# endif
#endif
long main() { return f1() + f2() + f3() + f4() + f5(); }
