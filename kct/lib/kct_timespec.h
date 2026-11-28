/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_timespec.h: answers #include for timespec.h (19). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_TIMESPEC_H 1
/* Pure deterministic timespec constants and layout (NO clock calls per Rule 4) */
#define TIMESPEC_HZ 1000000000
struct kct_timespec {
    long tv_sec;
    long tv_nsec;
};
