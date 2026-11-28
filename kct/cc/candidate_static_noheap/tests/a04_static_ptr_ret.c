static char *skip_one(char *s) { return s + 1; }
int main(void) { char *p; p = skip_one("ab"); return p[0]; }
