/*
ATOM        kct_argc
WORD        INTERNAL
MEANING     Astra_R14_Argument_Contract: return nonnegative process argument count
INPUTS      none
OUTPUT      long - nonnegative argc supplied at process entry
ERRORS      none
SYSCALLS    none (reads process entry frame via sys_argp)
DETERMINISM deterministic over process startup vector; read-only, no globals, no strings, no helper calls
BOUND       O(1) single word load from sys_argp()[0]
FAILS LEAVE process startup data untouched
ORACLE      native Linux x86-64 process entry stack via kct/cc/stage1_4/shim14.c
*/

long *sys_argp(void);

long kct_argc(void)
{
    long *p;
    long c;

    p = sys_argp();
    c = p[0];
    if (c < 0) {
        return 0;
    }
    return c;
}
