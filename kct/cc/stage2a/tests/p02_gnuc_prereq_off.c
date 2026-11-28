/* NOTE 101 | KCT STAGE 2A probe p02 | features.h's __GNUC_PREREQ with no __GNUC__ (KCT is not GNU C) */
#if defined __GNUC__ && defined __GNUC_MINOR__
# define __GNUC_PREREQ(maj, min) \
	((__GNUC__ << 16) + __GNUC_MINOR__ >= ((maj) << 16) + (min))
#else
# define __GNUC_PREREQ(maj, min) 0
#endif
#if __GNUC_PREREQ (4, 7)
long main() { return 1; }
#else
long main() { return 7; }
#endif
