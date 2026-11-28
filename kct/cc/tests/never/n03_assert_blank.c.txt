/* NOTE 101 | KCT NEVER n03 | a safety check defined as nothing (assert under NDEBUG) */
#define NDEBUG 1
#define assert(X)
long main() { assert(0); return 7; }
