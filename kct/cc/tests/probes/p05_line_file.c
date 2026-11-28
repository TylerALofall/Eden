long f() { return __LINE__; }
char *g() { return __FILE__; }
#line 100 "x.c"
long h() { return __LINE__; }
char *i() { return __FILE__; }
char *d() { return __DATE__; }
char *t() { return __TIME__; }
#define here __LINE__
long j() { return here; }
long main() { return 0; }
