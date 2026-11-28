# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | GAUNTLET tool: clang as an outside oracle for kct_split's FUNC pieces (host bash, A-41: EYES ONLY - test equipment)
# For each file: a copy with its #include lines blanked (same line count) goes through clang's syntax tree;
# every function DEFINITION clang finds in the file's own text must be a FUNC piece of the same name
# whose lines contain clang's lines. Functions clang builds from macros (scratch space) are counted apart.
# usage: bash kct/gauntlet/tools/run_oracle.sh <tree root> <list> <index dir> <out dir>
export LC_ALL=C
R=$1
L=$2
X=$3
O=$4
H=$(cd "$(dirname "$0")" && pwd)
mkdir -p "$O"
: > "$O/rows.txt"
: > "$O/unmatched.txt"
while read -r f; do
  sed -E 's/^[[:space:]]*#[[:space:]]*(include|include_next|import)([^A-Za-z0-9_].*)?$//' "$R/$f" > "$O/t.c"
  clang -fsyntax-only -ferror-limit=0 -w -std=gnu99 -fno-color-diagnostics -x c -Xclang -ast-dump "$O/t.c" 2> /dev/null | awk -f "$H/ast_funcs.awk" > "$O/c.txt"
  awk '$2 == "FUNC" { split($0, a, " [|] "); sub(/^name /, "", a[2]); print a[2], $5, $6 }' "$X/$f.idx" > "$O/m.txt"
  awk -v f="$f" -v U="$O/unmatched.txt" 'FNR == NR { n[NR] = $1; b[NR] = $2; e[NR] = $3; m = NR; next }
    $4 == "GENERATED" { gen++; next }
    { ok = 0; ok2 = 0; for (i = 1; i <= m; i++) { if (n[i] == $1 && b[i] <= $2 && $3 <= e[i]) ok = 1; if (n[i] == $1 && b[i] <= $3 && $3 <= e[i]) ok2 = 1 }; if (ok2) endok++
      if (ok) good++; else { bad++; print f, $1, $2, $3 >> U } }
    END { print f, "mine=" m + 0, "clang_text=" good + bad, "matched=" good + 0, "unmatched=" bad + 0, "end_matched=" endok + 0, "generated=" gen + 0 }' "$O/m.txt" "$O/c.txt" >> "$O/rows.txt"
done < "$L"
rm -f "$O/t.c" "$O/c.txt" "$O/m.txt"
