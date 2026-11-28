# KCT Candidate: File-Scope Static Function Pass + Permanent Heap-Family Refusal (rc=78)
# Built by Gemini on 2026-11-23 against r47 hypervision/kct/cc/stage2a/kct_cc.c
# 7-bit clean ASCII; P1 root property (lines 3-2253 == layer6_m2/M2.c lines 1-2251) preserved.

WHAT THIS CANDIDATE DOES:
1. Permanent heap-family refusal (rc=78 via pp_die_name):
   Any identifier outside comments and string/char literals matching (case-insensitive):
   malloc, calloc, realloc, memalign, valloc, aligned_alloc, alloca, cfree (any substring)
   or exact free / xfree / prefix free_ / suffix _free is refused at compile time with rc=78
   before M2, m0, or hex2 run.
2. File-scope static function linkage:
   Strips 'static' ONLY at brace depth 0, paren depth 0, directly before a function
   declarator (<type> <name> '('). Leaves function-local static variables (refused rc=25),
   file-scope static globals/arrays, static struct tags, parameter static, and double
   static (refused rc=20) untouched so stateful or invalid uses never pass.

NOTE FOR ASTRA (NEVER ROWS):
- n05_malloc_wrapper.c (lemon_malloc) and n06_alloc_pointer.c (mallocproc) stay REFUSED,
  now caught directly by the allocator gate (rc=78) instead of rc=20.
- All other NEVER and WATCH rows (n01-n04, n07-n08, w01-w03) are unchanged.
- All 194 accepted trunk .c files compile to byte-identical M0.

HOW TO VERIFY (from the hypervision root directory):
  bash /path/to/kct_static_noheap_candidate/STATIC_NOHEAP_CHECKS.sh
