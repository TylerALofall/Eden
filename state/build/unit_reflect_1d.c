#include "kct_sub_reflect_1d.c"
long sol_eval(long x)
{
    return fn_reflect_1d(x);
}
#include "kct_shared_probe.c"
