/* NOTE 101 | GAUNTLET DESIGN NOTE 1 probe p10 | a struct tag nobody defined */
int h(void) { struct pt p; p.x = 1; return p.x; }
