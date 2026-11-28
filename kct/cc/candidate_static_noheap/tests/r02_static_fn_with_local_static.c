static int f(void) { static int c; c = 5; return c; }
int main(void) { return f(); }
