/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_uio.h: answers #include for sys/uio.h (18). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_UIO_H 1
/* Linux sys/uio.h iovec layout and limits */
#define UIO_MAXIOV 1024
struct iovec {
    void *iov_base;
    unsigned long iov_len;
};
