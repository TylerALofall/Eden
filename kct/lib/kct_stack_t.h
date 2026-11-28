/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | kct_stack_t.h: answers #include for stack_t.h (22) (bits/types/stack_t.h). 7-bit ASCII, A-21 subset, zero heap, zero float, deterministic. */

#define KCT_HDR_KCT_STACK_T_H 1
/* Linux x86-64 stack_t layout and SS_* constants */
#define SS_ONSTACK 1
#define SS_DISABLE 2
#define MINSIGSTKSZ 2048
#define SIGSTKSZ 8192
struct kct_sigaltstack {
    void *ss_sp;
    int ss_flags;
    unsigned long ss_size;
};
