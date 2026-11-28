/* a test file for the cutter: { not a brace } */
#include <stdio.h>
#include "local.h"
#define LIMIT 10
#define TWICE(a) ((a) + (a) + LIMIT)

#ifdef __cplusplus
extern "C" {
#endif

struct point { int x; int y; };
typedef unsigned long word_t;
typedef int (*cmp_fn) (void const *, void const *);
enum color { red, green = 2, blue };
extern int counter;
static char const *const names[] = { "a{", "b;", "c}" };
int total = 0, other;
static int helper (int v);

static int
helper (int v)
{
  char c = '{';
  if (v > LIMIT)
    return v;
  return c == '}' ? 1 : 0;
}

#if HAVE_FAST
int pick (void) { return 1; }
#else
int pick (void) { return 2; }
#endif

#ifdef WANT_STATIC
static
#endif
int lone (void) { return 3; }

int braces (int a)
{
#if X
  if (a) {
#endif
    a = a + 1;
#if X
  }
#endif
  return a;
}
;
#ifdef __cplusplus
}
#endif
