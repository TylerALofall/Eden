#include "kct_sub_fixture_broken.c"
long sol_eval(long x)
{
    return fn_fixture_broken(x);
}
#include "kct_shared_probe.c"
