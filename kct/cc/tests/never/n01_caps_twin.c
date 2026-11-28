/* NOTE 101 | KCT NEVER n01 | lemon.c line 16: an all-caps twin, a function-like macro hiding a cast */
#define ISSPACE(X) isspace((unsigned char)(X))
long main() { return ISSPACE(32); }
