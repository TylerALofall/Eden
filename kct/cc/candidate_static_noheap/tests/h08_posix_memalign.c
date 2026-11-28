int f(void **p, long a, long b) { return posix_memalign(p, a, b); }
int main(void) { return 0; }
