# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): the checks behind kct/ROUND1_ATOMS_glibc_2.44.txt; paths are the cutter session's scratchpad
# Test equipment for the glibc round 1 record (host tool, declared under A-41).
# Every value is computed first; a tool error makes the value ERR, so a
# broken command can never look like a pass.
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
H=$S/pkg_kct/hypervision
cd "$H" || exit 99
RS=kct/ROUND1_RESULTS_glibc_2.44.txt
PF=kct/ROUND1_PREDICT_glibc_2.44.txt
NF=kct/ROUND1_ATOMS_NAMED_glibc_2.44.txt
GF=kct/ROUND1_GATE1_glibc_2.44.txt
n=0; bad=0
val() { local out; out=$("$@") || { echo ERR; return; }; echo "$out"; }
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS C$n $1 [$2]"; else echo "FAIL C$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }

shaok() { echo "$1  $2" | sha256sum -c --quiet >/dev/null 2>&1 && echo ok || echo no; }
chk "tarball sha256 == 37f600f2...c667" "$(shaok 37f600f2bef3c5e8300147059568b2a2e40a7ad6ccc65ce942556d49429cc667 "$Q/glibc_dl/glibc-2.44.tar.xz")" ok
chk "sig sha256 == 44aabe60...3ec6" "$(shaok 44aabe605a02a56959bab51b92d985945db66dbd0117debe3d741252b2133ec6 "$Q/glibc_dl/glibc-2.44.tar.xz.sig")" ok
gpgv --keyring "$Q/dl/gnu-keyring.gpg" "$Q/glibc_dl/glibc-2.44.tar.xz.sig" "$Q/glibc_dl/glibc-2.44.tar.xz" >/dev/null 2>&1; chk "gpgv exit code" "$?" 0
chk ".c files" "$(val wc -l < "$Q/g_all_c.txt")" 11440
chk ".h files" "$(val wc -l < "$Q/g_all_h.txt")" 3523

data_rows=$(grep -v '^#' "$GF" | wc -l)
rc0=$(grep -c ' rc=0 ' "$GF")
rc9=$(grep -c ' rc=9 ' "$GF")
chk "gate 1 rows / gate_scan exit 0 / exit 9" "$data_rows/$rc0/$rc9" "14963/14960/3"
inc0=$(wc -l < "$Q/g_gate1_final.txt")
incw=$(awk '$2 > 0' "$Q/g_gate1_final.txt" | wc -l)
pass1=$(wc -l < "$Q/g_round1_inputs.txt")
chk "gate 1: inc=0 by gate_scan / with include-word # line / pass" "$inc0/$incw/$pass1" "1893/81/1812"

head -n "$(wc -l < "$S/g_record_as_logged.txt")" kct/ROUND1_ATOMS_glibc_2.44.txt | cmp -s - "$S/g_record_as_logged.txt"; chk "record header (first lines) unchanged since its PREDICT log line (cmp exit)" "$?" 0
ph=$(sha256sum "$PF" | cut -d' ' -f1)
grep -q "$ph" hypervision_log_body.txt; chk "prediction file sha256 appears in the log (grep exit)" "$?" 0

rows=$(grep -v '^#' "$RS" | wc -l)
chk "results rows" "$rows" 3624
pairs=$(grep -v '^#' "$RS" | awk '{print $1 " " $2}' | sort -u | wc -l)
notwo=$(grep -v '^#' "$RS" | awk '{print $1}' | sort | uniq -c | awk '$1 != 2' | wc -l)
chk "distinct file+variant pairs / files without exactly 2 rows" "$pairs/$notwo" "3624/0"

adm=$(grep -v '^#' "$RS" | awk '$3=="m2=0" && $4=="m0=0" && $5=="hex2=0" {print $1}' | sort -u | wc -l)
admc=$(grep -v '^#' "$RS" | awk '$3=="m2=0" && $4=="m0=0" && $5=="hex2=0" {print $1}' | sort -u | grep -c '\.c$')
admh=$(grep -v '^#' "$RS" | awk '$3=="m2=0" && $4=="m0=0" && $5=="hex2=0" {print $1}' | sort -u | grep -c '\.h$')
chk "admitted (A or B 0 0 0) / .c / .h" "$adm/$admc/$admh" "231/208/23"
named=$(grep -v '^#' "$NF" | wc -l)
chk "admitted defining functions of their own" "$named" 39
grep -q -E '(: | )(malloc|calloc|realloc|free|alloca|aligned_alloc|posix_memalign|memalign|valloc|pvalloc|reallocarray|strdup|xmalloc)( |$)' "$NF"
chk "allocator-named definitions among admitted (grep exit 1 = none)" "$?" 1

# predictions: build the per-file prediction map once
awk '!/^#/ {print $2, $1}' "$PF" | sort > "$Q/chk_pred.txt"
grep -v '^#' "$RS" | sort > "$Q/chk_res.txt"
join "$Q/chk_res.txt" "$Q/chk_pred.txt" > "$Q/chk_joined.txt"
jrows=$(wc -l < "$Q/chk_joined.txt")
chk "every result row matched to a prediction (join rows)" "$jrows" 3624
# joined columns: path variant m2 m0 hex2 owndefs msg PRED
p1=$(awk '$8=="PRED_M2_FAIL" && $3=="m2=0" {print $1}' "$Q/chk_joined.txt" | sort -u | wc -l)
p1n=$(awk '$8=="PRED_M2_FAIL" {print $1}' "$Q/chk_joined.txt" | sort -u | wc -l)
chk "PREDICTION 1: PRED_M2_FAIL files / of them passing m2" "$p1n/$p1" "1482/0"
p2n=$(awk '$8=="PRED_CLEAN_SMALL" {print $1}' "$Q/chk_joined.txt" | sort -u | wc -l)
p2miss=$(awk '$8=="PRED_CLEAN_SMALL" && (($2=="A" && !($3=="m2=0" && $4=="m0=0" && $5=="hex2=7")) || ($2=="B" && !($3=="m2=0" && $4=="m0=0" && $5=="hex2=0" && $6=="owndefs=0"))) {print $1}' "$Q/chk_joined.txt" | sort -u | wc -l)
chk "PREDICTION 2: PRED_CLEAN_SMALL files / missing the prediction" "$p2n/$p2miss" "145/0"
p3n=$(awk '$8=="PRED_CLEAN" && $2=="A" {print $1}' "$Q/chk_joined.txt" | wc -l)
p3=$(awk '$8=="PRED_CLEAN" && $2=="A" && ($3=="m2=5" || $3=="m2=25") {print $1}' "$Q/chk_joined.txt" | wc -l)
most=no; [ "$p3n" -gt 0 ] && [ $((p3 * 2)) -gt "$p3n" ] && most=yes
chk "PREDICTION 3: most PRED_CLEAN stop at m2 with 5 or 25 ($p3 of $p3n)" "$most" yes
few=no; [ "$named" -lt 20 ] && few=yes
chk "PREDICTION 4: fewer than 20 atoms with functions of their own ($named)" "$few" yes
echo "VERDICT checks=$n failed=$bad"
