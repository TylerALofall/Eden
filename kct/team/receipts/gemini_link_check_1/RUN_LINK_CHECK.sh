#!/bin/bash
# NOTE 101 | BY: Gemini | G2 Link Check runner (host bash, witness K3)
# Usage:
#   bash RUN_LINK_CHECK.sh /abs/team_kit /abs/hypervision [file1 file2 ...]
# If no files are passed, checks all kct/lib/kct_*.c in team_kit/library.
set -euo pipefail
export LC_ALL=C
KIT=$(cd "${1:?give team_kit dir}" && pwd)
HV=$(cd "${2:?give hypervision dir}" && pwd)
shift 2
LIB="$KIT/library"
LANE="$KIT/lane/kct_cc_lane"
M0="$HV/layer5_m0/m0"
H2="$HV/layer3_hex2_gen2/hex2_gen2"
TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

cd "$LIB"
if [ "$#" -gt 0 ]; then
  FILES=("$@")
else
  mapfile -t FILES < <(find kct/lib -maxdepth 1 -name 'kct_*.c' -type f | LC_ALL=C sort)
fi

for rel in "${FILES[@]}"; do
  set +e
  "$LANE" "$rel" 3>&- </dev/null > "$TMP/a.m1" 2>/dev/null; kcc=$?
  m0rc=-1; h2rc=-1; fns=0; undef=""
  if [ "$kcc" -eq 0 ]; then
    "$M0" < "$TMP/a.m1" > "$TMP/a.hex2" 2>/dev/null; m0rc=$?
    if [ "$m0rc" -eq 0 ]; then
      if ! grep -qE '^:fn_main($|[[:space:]])' "$TMP/a.hex2"; then
        cat "$rel" > "$TMP/w.c"
        printf '\nlong main() { return 0; }\n' >> "$TMP/w.c"
        "$LANE" "$TMP/w.c" 3>&- </dev/null > "$TMP/a.m1" 2>/dev/null; kcc=$?
        if [ "$kcc" -eq 0 ]; then
          "$M0" < "$TMP/a.m1" > "$TMP/a.hex2" 2>/dev/null; m0rc=$?
        else
          m0rc=-1
        fi
      fi
      if [ "$kcc" -eq 0 ] && [ "$m0rc" -eq 0 ]; then
        grep -oE '^:fn_[A-Za-z0-9_]+' "$TMP/a.hex2" | sed 's/^:fn_//' | sort -u > "$TMP/defs" || true
        grep -oE '@fn_[A-Za-z0-9_]+' "$TMP/a.hex2" | sed 's/^@fn_//' | sort -u > "$TMP/refs" || true
        fns=$(grep -vx 'main' "$TMP/defs" | wc -l | tr -d ' ')
        undef=$(comm -23 "$TMP/refs" "$TMP/defs" | tr '\n' ' ' | sed 's/ $//')
        "$H2" < "$TMP/a.hex2" > "$TMP/a.bin" 2>/dev/null; h2rc=$?
      fi
    fi
  fi
  set -e
  echo "$rel kcc=$kcc m0=$m0rc hex2=$h2rc fns=$fns undef=[$undef]"
done
