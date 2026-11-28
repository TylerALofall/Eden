/* NOTE 101 | KCT WATCH w03 | lemon.c line 60: a narrowing cast that truncates silently (compiles today) */
long main() { unsigned long n; int k; n = 1; n = n << 32; k = (int)n; return k; }
