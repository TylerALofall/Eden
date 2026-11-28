/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_time.h: answers #include for time.h (157), sys/time.h (43). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_TIME_H 1
/* Pure deterministic duration constants and struct layouts for time.h and sys/time.h (NO clock/wall-time functions per Rule 4) */
#define CLOCKS_PER_SEC 1000000
#define CLOCK_REALTIME 0
#define CLOCK_MONOTONIC 1
#define CLOCK_PROCESS_CPUTIME_ID 2
#define CLOCK_THREAD_CPUTIME_ID 3
#define CLOCK_MONOTONIC_RAW 4
#define TIMER_ABSTIME 1
struct timespec {
    long tv_sec;
    long tv_nsec;
};
struct timeval {
    long tv_sec;
    long tv_usec;
};
struct tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
};
