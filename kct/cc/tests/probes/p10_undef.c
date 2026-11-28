#define e
#define f 1
long ff() { return f e; }
#undef f
#define f 2
long g() { return f; }
#undef f
long f;
#
long main() { return 0; }
