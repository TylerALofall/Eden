/* NOTE 101 | KCT NEVER n06 | lempar.c line 382: the allocator handed in as a function pointer */
void *parse_alloc(void *(*mallocproc)(unsigned long)) { return (*mallocproc)(8); }
long main() { return 0; }
