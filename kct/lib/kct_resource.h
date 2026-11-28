/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_resource.h: answers #include for sys/resource.h (29). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_RESOURCE_H 1
/* Linux x86-64 sys/resource.h limit IDs and rlimit layout */
#define RLIMIT_CPU 0
#define RLIMIT_FSIZE 1
#define RLIMIT_DATA 2
#define RLIMIT_STACK 3
#define RLIMIT_CORE 4
#define RLIMIT_RSS 5
#define RLIMIT_NPROC 6
#define RLIMIT_NOFILE 7
#define RLIMIT_MEMLOCK 8
#define RLIMIT_AS 9
#define RLIMIT_LOCKS 10
#define RLIM_NLIMITS 16
#define PRIO_PROCESS 0
#define PRIO_PGRP 1
#define PRIO_USER 2
struct rlimit {
    unsigned long rlim_cur;
    unsigned long rlim_max;
};
