#include "kct_sub_murmur_fmix.c"
long sol_eval(long x)
{
    return fn_murmur_fmix(x);
}
#include "kct_shared_probe.c"
