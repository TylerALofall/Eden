/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_select.h: answers #include for select.h (20) (sys/select.h). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_SELECT_H 1
/* POSIX sys/select.h fd_set constants and layout */
#define FD_SETSIZE 1024
struct kct_fd_set {
    unsigned long fds_bits[16];
};
