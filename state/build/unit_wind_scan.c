#include "kct_sub_wind_scan.c"
long sol_eval(long x)
{
    return fn_wind_scan(x);
}
#include "kct_shared_probe.c"
