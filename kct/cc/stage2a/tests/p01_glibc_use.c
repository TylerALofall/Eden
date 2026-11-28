/* NOTE 101 | KCT STAGE 2A probe p01 | include/features.h's own form: __GLIBC_USE(F) pastes a name */
#define __GLIBC_USE(F) __GLIBC_USE_ ## F
#define __GLIBC_USE_ISOC23 0
#define __GLIBC_USE_IEC_60559_BFP_EXT 1
#if __GLIBC_USE (ISOC23)
long main() { return 1; }
#elif __GLIBC_USE (IEC_60559_BFP_EXT) || __GLIBC_USE (ISOC23)
long main() { return 2; }
#else
long main() { return 3; }
#endif
