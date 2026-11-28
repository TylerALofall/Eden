/* KCT ATOM VAULT | kct_errno_is_err | 7-bit clean, no include, no call, no syscall, m2 + C99 dual-safe */

/*
 * Returns 1 if status code is non-zero (error), else 0 (OK).
 */

long kct_errno_is_err(long code)
{
    if (code != 0) {
        return 1;
    }
    return 0;
}
