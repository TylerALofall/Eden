/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_sem.h: answers #include for sem.h (11) (sys/sem.h). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_SEM_H 1
/* Linux sys/sem.h semaphore operation constants */
#define SEM_UNDO 4096
#define GETPID 11
#define GETVAL 12
#define GETALL 13
#define GETNCNT 14
#define GETZCNT 15
#define SETVAL 16
#define SETALL 17
struct sembuf {
    unsigned short sem_num;
    short sem_op;
    short sem_flg;
};
