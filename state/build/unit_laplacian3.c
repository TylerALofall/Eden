#include "kct_sub_laplacian3.c"
long sol_eval(long x)
{
    return fn_laplacian3(x);
}
#include "kct_shared_probe.c"
