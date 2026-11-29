#include "kct_sub_fog_atten.c"
long sol_eval(long x)
{
    return fn_fog_atten(x);
}
#include "kct_shared_probe.c"
