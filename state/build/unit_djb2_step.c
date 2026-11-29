#include "kct_sub_djb2_step.c"
long sol_eval(long x)
{
    return fn_djb2_step(x);
}
#include "kct_shared_probe.c"
