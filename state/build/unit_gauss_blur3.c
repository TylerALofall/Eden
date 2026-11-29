#include "kct_sub_gauss_blur3.c"
long sol_eval(long x)
{
    return fn_gauss_blur3(x);
}
#include "kct_shared_probe.c"
