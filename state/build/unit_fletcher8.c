#include "kct_sub_fletcher8.c"
long sol_eval(long x)
{
    return fn_fletcher8(x);
}
#include "kct_shared_probe.c"
