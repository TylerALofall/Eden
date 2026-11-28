/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_syslog.h: answers #include for syslog.h (12). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_SYSLOG_H 1
/* POSIX syslog.h priority and facility constants */
#define LOG_EMERG 0
#define LOG_ALERT 1
#define LOG_CRIT 2
#define LOG_ERR 3
#define LOG_WARNING 4
#define LOG_NOTICE 5
#define LOG_INFO 6
#define LOG_DEBUG 7
#define LOG_PID 1
#define LOG_CONS 2
#define LOG_NDELAY 8
#define LOG_USER 8
#define LOG_DAEMON 24
