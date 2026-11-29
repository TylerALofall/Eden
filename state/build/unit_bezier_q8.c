#include "kct_sub_bezier_q8.c"
long sol_eval(long x)
{
    return fn_bezier_q8(x);
}
#include "kct_shared_probe.c"
