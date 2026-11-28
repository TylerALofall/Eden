int f(int x) { if (x) { static int c; return c; } return 0; }
int main(void) { return f(1); }
