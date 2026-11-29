#include "kct_sub_smoothstep8.c"
long sol_eval(long x)
{
    return fn_smoothstep8(x);
}
#include "kct_shared_probe.c"
