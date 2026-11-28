/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_stat.h: answers #include for sys/stat.h (161). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_STAT_H 1
/* Linux x86-64 sys/stat.h constants and pure data layout (S_IF*, S_IR*, S_IW*, S_IX*, UTIME_* are already in master menu) */
#define STATX_TYPE 1
#define STATX_MODE 2
#define STATX_NLINK 4
#define STATX_UID 8
#define STATX_GID 16
#define STATX_ATIME 32
#define STATX_MTIME 64
#define STATX_CTIME 128
#define STATX_INO 256
#define STATX_SIZE 512
#define STATX_BLOCKS 1024
#define STATX_BASIC_STATS 2047
struct kct_stat {
    unsigned long st_dev;
    unsigned long st_ino;
    unsigned long st_nlink;
    unsigned int st_mode;
    unsigned int st_uid;
    unsigned int st_gid;
    int st_pad0;
    unsigned long st_rdev;
    long st_size;
    long st_blksize;
    long st_blocks;
    long st_atime_sec;
    long st_atime_nsec;
    long st_mtime_sec;
    long st_mtime_nsec;
    long st_ctime_sec;
    long st_ctime_nsec;
};
