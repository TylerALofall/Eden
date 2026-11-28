/* NOTE 101 | GAUNTLET DESIGN NOTE 1 probe p01 | a missing call and a global, alone */
int g_count;
int add_one(int x) { return helper_missing(x) + 1 + g_count; }
