# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | kct_load_all.sh - ONE COMMAND, ANY MODEL, ANY TIME: every file on our permanent list
# through the KCT compiler. The Architect, 2026-11-27: "Every model in any time should click one script and load all 2500 files
# in the KCT compiler as a tool call". THE OPTION B LAUNCHER (log 859): it starts only our CShell and the frozen compiler chain
# (kct/lane_fixed/kct_cc_lane, then layer5_m0/m0), in a fixed order, and decides nothing. The CShell (our C99 program) makes
# the permanent list from the trunk's MANIFEST.sha256 (every .c and .h under kct/lib/ and kct/gnu/) and counts the verdicts.
# usage, from anywhere:   sh /path/to/hypervision/kct/team/tools/kct_load_all.sh
# writes, in the trunk root: KCT_LOAD_LIST.txt (the list), KCT_LOAD_RESULTS.txt (per file: lane exit, m0 exit or -, path),
#   KCT_LOAD_REPORT.txt (every file that did not compile, then the totals). The screen gets the CShell's short lines only.
T=$(cd "$(dirname "$0")/../../.." && pwd) || exit 2
cd "$T" || exit 2
printf 'ours MANIFEST.sha256\n' | kct/team/tools/kct_cshell || exit 2
: > KCT_LOAD_RESULTS.txt
while IFS= read -r f; do
  kct/lane_fixed/kct_cc_lane < "$f" > KCT_LOAD_M1.tmp 2> /dev/null; a=$?
  b=-; [ "$a" -eq 0 ] && { layer5_m0/m0 < KCT_LOAD_M1.tmp > /dev/null 2>&1; b=$?; }
  printf '%s %s %s\n' "$a" "$b" "$f" >> KCT_LOAD_RESULTS.txt
done < KCT_LOAD_LIST.txt
printf 'tally KCT_LOAD_RESULTS.txt\n' | kct/team/tools/kct_cshell
