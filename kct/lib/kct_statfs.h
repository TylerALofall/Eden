/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_statfs.h: answers #include for sys/statfs.h (24). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_STATFS_H 1
/* Linux x86-64 sys/statfs.h pure layout */
struct statfs {
    long f_type;
    long f_bsize;
    unsigned long f_blocks;
    unsigned long f_bfree;
    unsigned long f_bavail;
    unsigned long f_files;
    unsigned long f_ffree;
    long f_fsid0;
    long f_namelen;
    long f_frsize;
    long f_flags;
};
