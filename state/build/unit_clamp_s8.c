#include "kct_sub_clamp_s8.c"
long sol_eval(long x)
{
    return fn_clamp_s8(x);
}
#include "kct_shared_probe.c"
