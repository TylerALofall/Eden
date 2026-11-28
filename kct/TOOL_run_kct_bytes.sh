# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): the conveyor that hands every coreutils 9.12 and glibc 2.44 file to the cartridge kct_bytes and keeps what it prints; it decides nothing
# Per file -> kb_perfile.txt: tree path kind CONTROL C1CONTROL BIDI ZERO_WIDTH TAG VARSEL INVISIBLE BADUTF8 TRAILWS NONASCII bytes lines exit
# Every HIT line -> kb_hits.txt: tree path kind HIT-line
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
KB=$S/cart_build/kct_bytes
PER=$Q/kb_perfile.txt
HITS=$Q/kb_hits.txt
: > "$PER"; : > "$HITS"
kind() {
  case "$1" in
    *.c|*.h|*.S|*.s) echo C ;;
    */Makefile*|Makefile*|*.mk|*.m4|*.ac|*.am|*.in|*/configure|configure|*.sh|*.awk|*.sed|*.pl|*.py) echo BUILD ;;
    *) echo OTHER ;;
  esac
}
for T in coreutils-9.12 glibc-2.44; do
  if [ "$T" = coreutils-9.12 ]; then R=$Q/src/$T; else R=$Q/glibc_src/$T; fi
  cd "$R" || exit 99
  find . -type f | sed 's|^\./||' | sort | while IFS= read -r f; do
    k=$(kind "$f")
    "$KB" < "$f" > "$Q/kb_one.out"; rc=$?
    awk -v t="$T" -v f="$f" -v k="$k" -v rc="$rc" '
      $1=="HIT" {print t, f, k, $0 > "/dev/stderr"}
      $1=="COUNT" {c[$2]=$3}
      $1=="SCANNED" {b=$2; l=$3}
      END {print t, f, k, c["CONTROL"]+0, c["C1CONTROL"]+0, c["BIDI"]+0, c["ZERO_WIDTH"]+0, c["TAG"]+0, c["VARSEL"]+0, c["INVISIBLE"]+0, c["BADUTF8"]+0, c["TRAILWS"]+0, c["NONASCII"]+0, b+0, l+0, rc}' "$Q/kb_one.out" >> "$PER" 2>> "$HITS"
  done
done
wc -l < "$PER"
