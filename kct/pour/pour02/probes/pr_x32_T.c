#undef __LP64__
#define __ILP32__ 1
#define _ILP32 1
#include <bits/timesize.h>
long main() {
    return __TIMESIZE;
}
