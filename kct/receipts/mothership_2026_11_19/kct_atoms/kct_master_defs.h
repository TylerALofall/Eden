/* KCT ATOM VAULT | kct_master_defs.h | 7-bit clean macro layer for kct_cpp v1 */
/* Pairs with kct_master_atoms.c so GNU/C99 files can compile through kct_cpp -> m2. */

/* Standard width and size aliases (x86-64 LP64: long and pointers are 64-bit) */
#define uint8_t   unsigned char
#define int8_t    signed char
#define uint16_t  unsigned short
#define int16_t   short
#define uint32_t  unsigned int
#define int32_t   int
#define uint64_t  unsigned long
#define int64_t   long
#define size_t    unsigned long
#define ssize_t   long
#define uintptr_t unsigned long
#define intptr_t  long
#define ptrdiff_t long
#define bool      unsigned long

/* Standard boolean, null, and EOF constants */
#define true      1
#define false     0
#define NULL      0
#define EOF       (-1)

/* Standard limits (x86-64 LP64) */
#define CHAR_BIT  8
#define SCHAR_MAX 127
#define UCHAR_MAX 255
#define SHRT_MAX  32767
#define USHRT_MAX 65535
#define INT_MAX   2147483647
#define UINT_MAX  4294967295U

/* Standard errno codes */
#define EPERM     1
#define ENOENT    2
#define EIO       5
#define ENOMEM    12
#define EACCES    13
#define EBUSY     16
#define EEXIST    17
#define EINVAL    22
#define ENOSPC    28
#define ERANGE    34
#define ENOSYS    38

/* Zero-codegen C99 qualifiers dissolved before m2 sees the token stream */
#define const
#define inline
#define restrict
#define __restrict
#define __extension__
