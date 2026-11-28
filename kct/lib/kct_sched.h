/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_sched.h: answers #include for sched.h (62). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_SCHED_H 1
/* Linux sched.h policy constants */
#define SCHED_OTHER 0
#define SCHED_FIFO 1
#define SCHED_RR 2
#define SCHED_BATCH 3
#define SCHED_IDLE 5
#define SCHED_DEADLINE 6
struct sched_param {
    int sched_priority;
};
