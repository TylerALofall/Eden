# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | NEVER_CHECKS: what SQLite's LEMON showed must never compile here, and the named holes that still do (host bash, A-41: EYES ONLY - records kct_cc's and m0's exit codes, decides nothing itself)
# Run from the hypervision root:  bash kct/cc/tests/never/NEVER_CHECKS.sh
# NEVER rows: kct_cc must refuse each file with the named code.
# WATCH rows: kct_cc and m0 accept each file today - holes named, not hidden,
# for a later KCT stage. When a stage closes one, its row fails; the expectation
# then moves only by a logged ruling. Every KCT change re-runs this file.
D=kct/cc/tests/never
T=$(mktemp) || exit 1
ck=0
bad=0
row() {
  f=$1; want=$2; kind=$3
  ./kct/cc/kct_cc "$D/$f" > "$T" 2>/dev/null 3>&- < /dev/null; got=$?
  if [ "$kind" = WATCH ] && [ $got -eq 0 ]; then
    ./layer5_m0/m0 < "$T" > /dev/null 2>&1; m=$?
    [ $m -ne 0 ] && got=$((100 + m))
  fi
  ck=$((ck + 1))
  if [ $got -eq $want ]; then
    echo "PASS $kind $f exit $got (want $want)"
  else
    bad=$((bad + 1))
    echo "FAILED $kind $f exit $got (want $want)"
  fi
}
row n01_caps_twin.c         41 NEVER
row n02_assert_include.c    64 NEVER
row n03_assert_blank.c      41 NEVER
row n04_yytestcase_blank.c  41 NEVER
row n05_malloc_wrapper.c    20 NEVER
row n06_alloc_pointer.c     20 NEVER
row n07_pragma_silence.c    20 NEVER
row n08_extension.c          5 NEVER
row w01_dead_guard.c         0 WATCH
row w02_private_blank.c      0 WATCH
row w03_int_truncation.c     0 WATCH
rm -f "$T"
echo "VERDICT checks=$ck failed=$bad"
