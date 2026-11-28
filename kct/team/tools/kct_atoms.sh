# NOTE 101 - THE TUNNEL MAP v1 | KCT | kct_atoms.sh - ONE COMMAND: WHICH OF OUR CODE FILES ARE ATOMS, BY OUR COMPILER.
# The Architect, 2026-11-28 (log 925): "An atom is a file that #includes no other file" - "It could be a function ! If it
# includes no other input files". usage, from anywhere:   sh /path/to/hypervision/kct/team/tools/kct_atoms.sh
# THE OPTION B LAUNCHER (log 859): it starts only our CShell and the frozen compiler chain (kct/lane_fixed/kct_cc_lane,
# then layer5_m0/m0) and decides nothing. The CShell lists every .c and .h the trunk's MANIFEST.sha256 names
# (KCT_CODE_LIST.txt); each goes through the chain from the trunk root; the compiler's own words about it are kept whole
# behind a marker line in KCT_ATOM_RAW.txt; the CShell reads them and writes KCT_ATOM_LIST.txt - ATOM (it compiles and the
# compiler took in no other file), MOLECULE n (it compiles and took in n files), REFUSED (it does not compile). All in the
# trunk root and ignored by git (they change whenever the trunk does). The screen gets the CShell's short lines only.
T=$(cd "$(dirname "$0")/../../.." && pwd) || exit 2
cd "$T" || exit 2
printf 'codes MANIFEST.sha256\n' | kct/team/tools/kct_cshell || exit 2
: > KCT_ATOM_RAW.txt
while IFS= read -r f; do
  kct/lane_fixed/kct_cc_lane < "$f" > KCT_ATOM_M1.tmp 2> KCT_ATOM_ERR.tmp; a=$?
  b=-; [ "$a" -eq 0 ] && { layer5_m0/m0 < KCT_ATOM_M1.tmp > /dev/null 2>&1; b=$?; }
  printf '\n@@KCT_FILE %s %s %s\n' "$a" "$b" "$f" >> KCT_ATOM_RAW.txt
  cat KCT_ATOM_ERR.tmp >> KCT_ATOM_RAW.txt
done < KCT_CODE_LIST.txt
printf 'atoms KCT_ATOM_RAW.txt\n' | kct/team/tools/kct_cshell
