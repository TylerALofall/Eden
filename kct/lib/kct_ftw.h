/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_ftw.h: answers #include for ftw.h (12). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_FTW_H 1
/* POSIX ftw.h file tree walk type and flag constants */
#define FTW_F 0
#define FTW_D 1
#define FTW_DNR 2
#define FTW_NS 3
#define FTW_SL 4
#define FTW_DP 5
#define FTW_SLN 6
#define FTW_PHYS 1
#define FTW_MOUNT 2
#define FTW_CHDIR 4
#define FTW_DEPTH 8
struct kct_ftw {
    int base;
    int level;
};
