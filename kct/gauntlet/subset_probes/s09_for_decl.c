/* NOTE 101 | GAUNTLET subset probe s09_for_decl | A-21 and the construct: for decl */
int f(void) { long s; s = 0; for (int i = 0; i < 3; i++) s += i; return s; }
