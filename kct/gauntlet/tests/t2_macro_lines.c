_GL_INLINE_HEADER_BEGIN
#ifndef X_INLINE
# define X_INLINE _GL_INLINE
#endif
typedef long word2_t;
DEFINE_THING (a, b)
DEFINE_THING (c, d)
weak_alias (__foo, foo)

int
alt (int v)
{
# if A
  if (v) {
# else
  {
# endif
    v = 1;
  }
  return v;
}
idx_t
typed_ret (void)
{
  return 0;
}
_GL_INLINE_HEADER_END
