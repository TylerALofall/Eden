#ifndef SOL_EDEN_ARGS
#define SOL_EDEN_ARGS
struct kct_obj {
    char *base;
    unsigned long cap;
};
#include "kct_argc.c"
#include "kct_arg.c"
#endif
