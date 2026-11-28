/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_mqueue.h: answers #include for mqueue.h (23). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_MQUEUE_H 1
/* POSIX mqueue.h mq_attr layout */
struct mq_attr {
    long mq_flags;
    long mq_maxmsg;
    long mq_msgsize;
    long mq_curmsgs;
};
