#include "kct_sub_fixture_steady.c"
long sol_eval(long x)
{
    return fn_fixture_steady(x);
}
#include "kct_shared_probe.c"
