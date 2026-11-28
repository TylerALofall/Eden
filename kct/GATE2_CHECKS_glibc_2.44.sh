# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): the checks behind kct/GATE2_DERIVED_glibc_2.44.txt; paths are the cutter session's scratchpad; each check prints the value it compared
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
H=$S/pkg_kct/hypervision
cd "$H" || exit 99
R=kct/GATE2_RESULTS_glibc_2.44.txt
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS C$n $1 [$2]"; else echo "FAIL C$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }

head -n "$(wc -l < "$S/g2_record_as_logged.txt")" kct/GATE2_DERIVED_glibc_2.44.txt | cmp -s - "$S/g2_record_as_logged.txt"
chk "record header unchanged since its PREDICT log line (cmp exit)" "$?" 0
grep -q "$(sha256sum kct/GATE2_PASS1_PREDICT_glibc_2.44.txt | cut -d' ' -f1)" hypervision_log_body.txt
chk "pass 1 prediction file sha256 in the log (grep exit)" "$?" 0
grep -q "$(sha256sum kct/GATE2_PASS2_PREDICT_glibc_2.44.txt | cut -d' ' -f1)" hypervision_log_body.txt
chk "pass 2 prediction file sha256 in the log (grep exit)" "$?" 0

rows=$(grep -v '^#' kct/GATE2_INCLUDES_glibc_2.44.txt | wc -l)
files=$(grep -v '^#' kct/GATE2_INCLUDES_glibc_2.44.txt | awk '$3=="include" || $3=="include_next" {print $1}' | sort -u | wc -l)
scan9=$(grep -c ' SCAN_RC_9 ' kct/GATE2_INCLUDES_glibc_2.44.txt)
chk "include lines / files with includes / files gate_scan could not read" "$rows/$files/$scan9" "46734/13148/3"

c1=$(awk '$2=="CANDIDATE"' "$Q/g2_pass1_cands.txt" | wc -l); b1=$(awk '$2=="BLOCKED"' "$Q/g2_pass1_cands.txt" | wc -l)
chk "pass 1 candidates / blocked" "$c1/$b1" "28/13120"
chk "pass 1 build rows" "$(awk '$1==1' "$R" | wc -l)" 60
awk '$1=="PRED_ADMIT" {print $2}' kct/GATE2_PASS1_PREDICT_glibc_2.44.txt | sort > "$Q/chk_g2_pa.txt"
awk '$1=="PRED_M2_FAIL" {print $2}' kct/GATE2_PASS1_PREDICT_glibc_2.44.txt | sort > "$Q/chk_g2_pf.txt"
awk '{print $1}' "$Q/g2_new_p1.txt" | sort > "$Q/chk_g2_d1.txt"
cmp -s "$Q/chk_g2_pa.txt" "$Q/chk_g2_d1.txt"
chk "pass 1 DERIVED == PRED_ADMIT exactly (cmp exit), count $(wc -l < "$Q/chk_g2_d1.txt")" "$?" 0
okf=$(awk '$1==1 {print $2, $5}' "$R" | awk 'NR==FNR{p[$1]=1; next} ($1 in p) && $2=="m2=0"' "$Q/chk_g2_pf.txt" - | wc -l)
chk "pass 1 PRED_M2_FAIL files ($(wc -l < "$Q/chk_g2_pf.txt")) with any m2=0 row" "$okf" 0

c2=$(awk '$2=="CANDIDATE"' "$Q/g2_pass2_cands.txt" | wc -l)
chk "pass 2 candidates / build rows / DERIVED" "$c2/$(awk '$1==2' "$R" | wc -l)/$(awk '{print $1}' "$Q/g2_new_p2.txt" | tr '\n' ' ')" "20/42/include/syscall.h "
d2=$(awk '$1==1{k=$2" "$3" "$4; v[k]=$5" "$6" "$7" "$9} $1==2{k=$2" "$3" "$4; if(k in v){m++; if(v[k]!=$5" "$6" "$7" "$9) d++}} END{print m+0 "/" d+0}' "$R")
chk "pass 2 retry rows compared with pass 1 / differing" "$d2" "40/0"

c3=$(awk '$2=="CANDIDATE"' "$Q/g2_pass3_cands.txt" | wc -l)
d3=$(awk '$1==1{k=$2" "$3" "$4; v[k]=$5" "$6" "$7" "$9} $1==3{k=$2" "$3" "$4; m++; if(!(k in v) || v[k]!=$5" "$6" "$7" "$9) d++} END{print m+0 "/" d+0}' "$R")
chk "pass 3 candidates / rows compared with pass 1 / differing / DERIVED" "$c3/$d3/$(wc -l < "$Q/g2_new_p3.txt")" "19/40/0/0"

atoms=$(awk '$2=="ATOM" {print $1}' "$Q/g2_accepted_p3.txt" | sort | cmp -s - "$Q/g_accepted_p0.txt" && echo same || echo differ)
chk "ATOMS list after gate 2 == round 1's 231 (count $(awk '$2=="ATOM"' "$Q/g2_accepted_p3.txt" | wc -l))" "$atoms" same
dn=$(grep -v '^#' kct/GATE2_DERIVED_LIST_glibc_2.44.txt | wc -l)
dina=$(grep -v '^#' kct/GATE2_DERIVED_LIST_glibc_2.44.txt | awk '{print $1}' | grep -c -x -F -f "$Q/g_accepted_p0.txt")
chk "DERIVED count / DERIVED paths also in ATOMS" "$dn/$dina" "10/0"
own=$(grep -v '^#' kct/GATE2_DERIVED_LIST_glibc_2.44.txt | grep -v -c 'own_functions=\[\]$')
chk "DERIVED files adding functions of their own" "$own" 0
grep -q -E '[[ ](malloc|calloc|realloc|free|alloca|aligned_alloc|posix_memalign|memalign|valloc|pvalloc|reallocarray|strdup|xmalloc)[] ]' kct/GATE2_DERIVED_LIST_glibc_2.44.txt
chk "allocator names among DERIVED (grep exit 1 = none)" "$?" 1
chk "PREDICTION: the fixed point by pass 3 (DERIVED in pass 3)" "$(wc -l < "$Q/g2_new_p3.txt")" 0
echo "VERDICT checks=$n failed=$bad"
