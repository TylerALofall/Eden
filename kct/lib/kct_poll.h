/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_poll.h: answers #include for poll.h (27) (sys/poll.h). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_POLL_H 1
/* Linux sys/poll.h event flags and pollfd layout */
#define POLLIN 1
#define POLLPRI 2
#define POLLOUT 4
#define POLLERR 8
#define POLLHUP 16
#define POLLNVAL 32
#define POLLRDNORM 64
#define POLLRDBAND 128
#define POLLWRNORM 256
#define POLLWRBAND 512
#define POLLRDHUP 8192
struct pollfd {
    int fd;
    short events;
    short revents;
};
