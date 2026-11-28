/* NOTE 101 | KCT WATCH w01 | the dead guard alone: unsigned compared below zero (compiles today) */
long f(unsigned long n) { if (n < 0) return 0; return 1; }
long main() { return f(5); }
