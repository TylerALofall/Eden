/* NOTE 101 | GAUNTLET DESIGN NOTE 1 probe p03 | p02 with the missing function defined */
int helper_missing(int x) { return x; }
int g_count;
int add_one(int x) { return helper_missing(x) + 1 + g_count; }
int main(void) { return 0; }
