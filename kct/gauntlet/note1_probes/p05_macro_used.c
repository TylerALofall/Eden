/* NOTE 101 | GAUNTLET DESIGN NOTE 1 probe p05 | the macro defined, then used in code */
#define TWICE(a) ((a) + (a))
int use_t(void) { return TWICE(3); }
