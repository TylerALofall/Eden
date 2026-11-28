# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash + grep -P, A-41): the byte scan behind kct/BYTESCAN_GNU.txt; read-only; paths are the cutter session's scratchpad
# Patterns proven first on a byte-built probe file (2 control lines, 3 direction flips, 2 invisible, 6 non-ASCII lines: all found).
# Output 1 (per file): tree path kind control_lines bidi_hits zero_width_hits nonascii_lines
# Output 2 (every hit): tree path kind CATEGORY line byte_offset
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
PER=$Q/bytescan_perfile.txt
HITS=$Q/bytescan_hits.txt
CTRL='[\x00-\x08\x0E-\x1F\x7F]'
BIDI='\xE2\x80[\xAA-\xAE]|\xE2\x81[\xA6-\xA9]|\xE2\x80[\x8E\x8F]|\xD8\x9C'
ZW='\xE2\x80[\x8B-\x8D]|\xE2\x81\xA0|\xEF\xBB\xBF'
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
    c=$(grep -a -c -P "$CTRL" "$f")
    b=$(grep -a -o -P "$BIDI" "$f" | wc -l)
    z=$(grep -a -o -P "$ZW" "$f" | wc -l)
    n=$(grep -a -c -P '[\x80-\xFF]' "$f")
    echo "$T $f $k $c $b $z $n" >> "$PER"
    if [ "$b" -gt 0 ]; then grep -a -n -b -o -P "$BIDI" "$f" | cut -d: -f1,2 | tr ':' ' ' | sed "s|^|$T $f $k BIDI |" >> "$HITS"; fi
    if [ "$z" -gt 0 ]; then grep -a -n -b -o -P "$ZW" "$f" | cut -d: -f1,2 | tr ':' ' ' | sed "s|^|$T $f $k ZERO_WIDTH |" >> "$HITS"; fi
    if [ "$c" -gt 0 ] && [ "$k" != OTHER ]; then grep -a -n -b -o -P "$CTRL" "$f" | cut -d: -f1,2 | tr ':' ' ' | sed "s|^|$T $f $k CONTROL |" >> "$HITS"; fi
  done
done
wc -l < "$PER"
