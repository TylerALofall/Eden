/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_wait.h: answers #include for sys/wait.h (20). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_WAIT_H 1
/* Linux sys/wait.h wait status option constants */
#define WNOHANG 1
#define WUNTRACED 2
#define WSTOPPED 2
#define WEXITED 4
#define WCONTINUED 8
#define WNOWAIT 16777216
