/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_fcntl.h: answers #include for fcntl.h (259). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_FCNTL_H 1
/* POSIX fcntl.h extra constants (O_*, F_*, AT_*, FD_CLOEXEC, POSIX_FADV_* are already in master menu) */
#define O_LARGEFILE 0
#define O_DIRECT 16384
#define O_NOATIME 262144
#define O_PATH 2097152
#define O_TMPFILE 4259840
#define AT_EMPTY_PATH 4096
#define AT_NO_AUTOMOUNT 2048
#define F_DUPFD_QUERY 1027
#define SPLICE_F_MOVE 1
#define SPLICE_F_NONBLOCK 2
#define SPLICE_F_MORE 4
#define SPLICE_F_GIFT 8
