/* ROUND 4 PART B ORACLE | slice 2: kct_read and kct_write | x86-64 LP64 Linux
   Written 2026-11-21 by Claude (a second Opus session, the part B seat) from
   kct/ROUND_4_ORDERS.txt and ROUND_4_PART_B_BRIEF.txt only. Part A was never
   seen.
   What it does: runs V1..V33 of vectors.txt in ONE process, in order. Before
   each vector it resets both objects. It applies the contract's checks by
   subtraction, and ONLY a range that passed them reaches the real system
   call, through read() or write(). A failed call (-1 with errno E) is turned
   back into -E: the raw value the system call itself returns.
   The report goes to fd 2; the bytes of each write land on fd 1.
   Build and run, from this folder:
     gcc -std=c99 -pedantic -Wall -Wextra -Werror -O2 oracle.c -o oracle
     ./oracle < in.txt > out.txt 2> report.txt; echo $?          (0)
     cmp report.txt expect_report.txt; cmp out.txt expect_out.txt
   It refuses (exit 10..13) unless fd 0 is a regular file opened read-only at
   position 0 and fd 1 is an empty regular file opened write-only: the
   expectations hold only on that harness. Exit 20..22 means the kernel did
   something this oracle does not expect (more bytes than asked, or a byte
   changed outside the range a read reported); 30 means the report did not
   reach fd 2. */
#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#define OBJ_A_CAP 16
#define OBJ_B_CAP 10
#define WIN_OFF 4
#define WIN_CAP 8
/* computed, as the judge must compute them (m2 refuses the MAX literal) */
#define MAX ((unsigned long)0 - 1)
#define BADFD ((long)0 - 1)

struct kct_obj { char *base; unsigned long cap; };

enum action { RD, WR };
enum handle { A, AW, B, NUL, BAD };

struct vector {
    enum action act;
    long fd;
    enum handle h;
    unsigned long off;
    unsigned long n;
};

static const struct vector vectors[] = {
    { RD, 0,     A,   4,   12  },  /* V1  fits exactly: offset + count == cap */
    { RD, 0,     A,   4,   13  },  /* V2  one byte too many */
    { RD, 0,     A,   0,   3   },  /* V3  the next bytes: V2 read nothing */
    { RD, 0,     A,   16,  0   },  /* V4  offset == cap, count 0 */
    { RD, 0,     A,   17,  0   },  /* V5  offset past cap, count 0 */
    { RD, 0,     A,   1,   MAX },  /* V6  count wrap */
    { RD, 0,     A,   MAX, 2   },  /* V7  offset wrap */
    { RD, 0,     NUL, 0,   1   },  /* V8  null handle */
    { RD, 0,     BAD, 0,   1   },  /* V9  null base, cap 0 */
    { RD, BADFD, A,   0,   4   },  /* V10 bad fd */
    { RD, 1,     A,   0,   4   },  /* V11 fd 1 is write-only */
    { RD, BADFD, A,   16,  0   },  /* V12 count 0 still makes its call */
    { RD, BADFD, A,   4,   13  },  /* V13 range checked before the call */
    { RD, BADFD, NUL, 0,   1   },  /* V14 null checked before the call */
    { RD, 0,     AW,  0,   8   },  /* V15 the window, exactly */
    { RD, 0,     AW,  1,   8   },  /* V16 one too many for the window */
    { RD, 0,     A,   2,   14  },  /* V17 past the end of in.txt */
    { RD, 0,     A,   0,   16  },  /* V18 at the end: 0 */
    { WR, 1,     B,   1,   3   },  /* V19 fits */
    { WR, 1,     B,   6,   4   },  /* V20 fits exactly: offset + count == cap */
    { WR, 1,     B,   6,   5   },  /* V21 source one byte too short */
    { WR, 1,     B,   10,  0   },  /* V22 offset == cap, count 0 */
    { WR, 1,     B,   11,  0   },  /* V23 offset past cap, count 0 */
    { WR, 1,     B,   1,   MAX },  /* V24 count wrap */
    { WR, 1,     B,   MAX, 2   },  /* V25 offset wrap */
    { WR, 1,     NUL, 0,   1   },  /* V26 null handle */
    { WR, 1,     BAD, 0,   1   },  /* V27 null base, cap 0 */
    { WR, BADFD, B,   0,   4   },  /* V28 bad fd */
    { WR, 0,     B,   0,   4   },  /* V29 fd 0 is read-only */
    { WR, BADFD, B,   10,  0   },  /* V30 count 0 still makes its call */
    { WR, 0,     B,   6,   5   },  /* V31 range checked before the call */
    { WR, 0,     NUL, 0,   1   },  /* V32 null checked before the call */
    { WR, 1,     B,   0,   10  },  /* V33 the whole source */
};

static char obj_a[OBJ_A_CAP];
static char obj_b[OBJ_B_CAP];
static const char start_a[] = "abcdefghijklmnop";
static const char start_b[] = "qrstuvwxyz";

/* The fd goes to read()/write() as an int; the kernel takes it as 32 bits
   either way. For the three fds used here (0, 1, BADFD = -1) nothing changes. */
static long oracle_read(long fd, struct kct_obj *dst, unsigned long doff,
                        unsigned long n)
{
    ssize_t r;
    if (dst == NULL || dst->base == NULL) return -1;
    if (doff > dst->cap || n > dst->cap - doff) return -3;
    r = read((int)fd, dst->base + doff, (size_t)n);
    if (r < 0) return -(long)errno;
    return (long)r;
}

static long oracle_write(long fd, struct kct_obj *src, unsigned long soff,
                         unsigned long n)
{
    ssize_t r;
    if (src == NULL || src->base == NULL) return -2;
    if (soff > src->cap || n > src->cap - soff) return -4;
    r = write((int)fd, src->base + soff, (size_t)n);
    if (r < 0) return -(long)errno;
    return (long)r;
}

/* every byte of obj outside [lo, hi) must still be its starting byte */
static int same_outside(const char *obj, const char *start, unsigned long cap,
                        unsigned long lo, unsigned long hi)
{
    unsigned long i;
    for (i = 0; i < cap; ++i)
        if ((i < lo || i >= hi) && obj[i] != start[i]) return 0;
    return 1;
}

int main(void)
{
    struct kct_obj ha, haw, hb, hbad;
    struct kct_obj *handles[5];
    char *object_of[5];
    unsigned long cap_of[5], win_of[5];
    struct stat st;
    unsigned long k, i, lo, hi;
    long r;
    int fl;

    if (sizeof start_a - 1 != OBJ_A_CAP || sizeof start_b - 1 != OBJ_B_CAP)
        return 9;

    /* the harness the expectations were measured on */
    if (fstat(0, &st) != 0 || !S_ISREG(st.st_mode)) return 10;
    fl = fcntl(0, F_GETFL);
    if (fl == -1 || (fl & O_ACCMODE) != O_RDONLY || lseek(0, 0, SEEK_CUR) != 0)
        return 11;
    if (fstat(1, &st) != 0 || !S_ISREG(st.st_mode) || st.st_size != 0)
        return 12;
    fl = fcntl(1, F_GETFL);
    if (fl == -1 || (fl & O_ACCMODE) != O_WRONLY || lseek(1, 0, SEEK_CUR) != 0)
        return 13;

    ha.base = obj_a;             ha.cap = OBJ_A_CAP;
    haw.base = obj_a + WIN_OFF;  haw.cap = WIN_CAP;
    hb.base = obj_b;             hb.cap = OBJ_B_CAP;
    hbad.base = NULL;            hbad.cap = 0;
    handles[A] = &ha;   object_of[A] = obj_a;  cap_of[A] = OBJ_A_CAP;  win_of[A] = 0;
    handles[AW] = &haw; object_of[AW] = obj_a; cap_of[AW] = OBJ_A_CAP; win_of[AW] = WIN_OFF;
    handles[B] = &hb;   object_of[B] = obj_b;  cap_of[B] = OBJ_B_CAP;  win_of[B] = 0;
    handles[NUL] = NULL; object_of[NUL] = NULL; cap_of[NUL] = 0;       win_of[NUL] = 0;
    handles[BAD] = &hbad; object_of[BAD] = NULL; cap_of[BAD] = 0;      win_of[BAD] = 0;

    for (k = 0; k < sizeof vectors / sizeof vectors[0]; ++k) {
        const struct vector *v = &vectors[k];
        struct kct_obj *h = handles[v->h];

        memcpy(obj_a, start_a, OBJ_A_CAP);
        memcpy(obj_b, start_b, OBJ_B_CAP);

        if (v->act == RD) r = oracle_read(v->fd, h, v->off, v->n);
        else r = oracle_write(v->fd, h, v->off, v->n);

        /* the kernel never does more than asked */
        if (r > 0 && (unsigned long)r > v->n) return 20;
        /* only a read that returned r > 0 may change bytes, and only the r
           bytes at the handle's base + offset; everything else is untouched */
        lo = 0; hi = 0;
        if (v->act == RD && r > 0) {
            lo = win_of[v->h] + v->off;
            hi = lo + (unsigned long)r;
        }
        if (!same_outside(obj_a, start_a, OBJ_A_CAP,
                          object_of[v->h] == obj_a ? lo : 0,
                          object_of[v->h] == obj_a ? hi : 0)) return 21;
        if (!same_outside(obj_b, start_b, OBJ_B_CAP,
                          object_of[v->h] == obj_b ? lo : 0,
                          object_of[v->h] == obj_b ? hi : 0)) return 22;

        fprintf(stderr, "V%lu ret=%ld dst=", k + 1, r);
        if (h != NULL && h->base != NULL)
            for (i = 0; i < cap_of[v->h]; ++i)
                fprintf(stderr, "%02x",
                        (unsigned int)(unsigned char)object_of[v->h][i]);
        fputc('\n', stderr);
    }
    if (fflush(stderr) != 0 || ferror(stderr)) return 30;
    return 0;
}
