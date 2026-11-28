/* NOTE 101 | KCT STAGE 2A probe p03 | the same macro with its arithmetic taken: a continued #define, shifts, nested parentheses */
#define __GNUC__ 4
#define __GNUC_MINOR__ 8
#if defined __GNUC__ && defined __GNUC_MINOR__
# define __GNUC_PREREQ(maj, min) \
	((__GNUC__ << 16) + __GNUC_MINOR__ >= ((maj) << 16) + (min))
#else
# define __GNUC_PREREQ(maj, min) 0
#endif
#if __GNUC_PREREQ (4, 9)
long main() { return 49; }
#elif __GNUC_PREREQ (4, 7)
long main() { return 47; }
#else
long main() { return 0; }
#endif
