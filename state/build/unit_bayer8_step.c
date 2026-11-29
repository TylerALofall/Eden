#include "kct_sub_bayer8_step.c"
long sol_eval(long x)
{
    return fn_bayer8_step(x);
}
#include "kct_shared_probe.c"
