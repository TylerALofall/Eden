static int str_keep(void) { char *s; s = "static int f(void)"; return s[0]; }
int main(void) { return str_keep(); }
