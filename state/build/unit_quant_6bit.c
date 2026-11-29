#include "kct_sub_quant_6bit.c"
long sol_eval(long x)
{
    return fn_quant_6bit(x);
}
#include "kct_shared_probe.c"
