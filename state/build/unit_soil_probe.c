#include "kct_sub_soil_probe.c"
long sol_eval(long x)
{
    return fn_soil_probe(x);
}
#include "kct_shared_probe.c"
