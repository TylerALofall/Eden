/* malloc calloc realloc free in comment */
static int ok_fn(void) { char *s; s = "malloc"; return s[0]; }
int main(void) { return ok_fn(); }
