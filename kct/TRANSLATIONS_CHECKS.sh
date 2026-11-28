# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): the checks behind kct/TRANSLATIONS_GNU.txt (forward and backward part); paths are the cutter session's scratchpad; each check prints the value it compared; predictions scored as written
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
K=$S/pkg_kct/hypervision/kct
P=$S/probes
W=$Q/tr_work
R=$Q/tr_both_ways.txt
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS C$n $1 [$2]"; else echo "FAIL C$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }
L11="ar fr hr ko nl pt ro sr uk zh_CN zh_TW"

head -n "$(wc -l < "$S/translations_as_logged.txt")" "$K/TRANSLATIONS_GNU.txt" | cmp -s - "$S/translations_as_logged.txt"
chk "record header unchanged since its PREDICT log line (cmp exit)" "$?" 0

got=$(od -An -v -tu1 "$P/probe2.mo" | awk -f "$K/TOOL_mo_read.awk" 2>/dev/null | sed -n 2p)
chk "mo reader on the hand-built catalog: hello -> h\\303\\263la" "$got" "$(printf 'hello\th\\303\\263la')"
awk -f "$K/TOOL_po_read.awk" "$P/probe.po" | awk -F'\t' '$1=="IN"{print $2 "\t" $3}' | sort > "$Q/chk_p1"; od -An -v -tu1 "$P/probe_from_po.mo" | awk -f "$K/TOOL_mo_read.awk" 2>/dev/null | sort > "$Q/chk_m1"
chk "probe.po vs its msgfmt catalog: entries / forward / backward" "$(wc -l < "$Q/chk_p1")/$(comm -23 "$Q/chk_p1" "$Q/chk_m1" | wc -l)/$(comm -13 "$Q/chk_p1" "$Q/chk_m1" | wc -l)" "7/0/0"
awk -f "$K/TOOL_po_read.awk" "$P/probe_pri.po" | awk -F'\t' '$1=="IN"{print $2 "\t" $3}' | sort > "$Q/chk_p2"; od -An -v -tu1 "$P/probe_pri.mo" | awk -f "$K/TOOL_mo_read.awk" 2>/dev/null | sort > "$Q/chk_m2"
chk "probe_pri.po (system-dependent) vs its catalog: forward / backward" "$(comm -23 "$Q/chk_p2" "$Q/chk_m2" | wc -l)/$(comm -13 "$Q/chk_p2" "$Q/chk_m2" | wc -l)" "0/0"

chk "catalog pairs run / GNU msgfmt exit 0 on all" "$(wc -l < "$R")/$(awk '$7==0' "$R" | wc -l)" "46/46"
chk "GNU tools stderr bytes over all runs" "$(cat "$W"/*.un_gmo_err "$W"/*.un_fresh_err "$W"/*.msgfmt_err | wc -c)" 0

h=0; for f in "$W"/*.po_in; do L=$(basename "$f" .po_in); a=$(awk -F'\t' '$1==""{s=$2; gsub(/POT-Creation-Date: [^\\]*\\012/, "", s); print s}' "$f"); b=$(awk -F'\t' '$1==""{print $2}' "$W/$L.mo_all"); [ "$a" = "$b" ] && h=$((h+1)); done
chk "headers equal once the POT-Creation-Date line is removed" "$h" 46
fwd=$(cat "$W"/*.fwd_miss | awk -F'\t' '$1!=""' | wc -l)
chk "FORWARD misses other than the header, all 46" "$fwd" 0
b35=0; for f in "$W"/*.bwd_extra; do L=$(basename "$f" .bwd_extra); case " $L11 " in *" $L "*) continue;; esac; b35=$((b35 + $(awk -F'\t' '$1!=""' "$f" | wc -l))); done
chk "BACKWARD extras other than the header, the 35 other catalogs" "$b35" 0
ok11=0; for L in $L11; do awk -F'\t' '$1!=""' "$W/$L.bwd_extra" | sort > "$Q/chk_x"; awk -F'\t' '$1 ~ /<PRI/ {for (v = 1; v <= 2; v++) {o = $1; t = $2; gsub(/<PRIdMAX>/, (v==1?"ld":"lld"), o); gsub(/<PRIdMAX>/, (v==1?"ld":"lld"), t); gsub(/<PRIuMAX>/, (v==1?"lu":"llu"), o); gsub(/<PRIuMAX>/, (v==1?"lu":"llu"), t); print o "\t" t}} $1 !~ /<PRI/ && $2 ~ /<PRI/ {t = $2; gsub(/<PRIdMAX>/, "lld", t); gsub(/<PRIuMAX>/, "llu", t); print $1 "\t" t}' "$W/$L.po_in" | sort -u > "$Q/chk_g"; cmp -s "$Q/chk_x" "$Q/chk_g" && ok11=$((ok11+1)); done
chk "BACKWARD extras in the 11 == the pre-spelled copies of their PRI messages, exactly" "$ok11" 11
rem=0; for L in $L11; do rem=$((rem + $(diff "$W/$L.un_fresh" "$W/$L.un_gmo" | grep -c '^<'))); done
chk "GNU limb: 35 match / 11 differ / lines removed or changed in the 11" "$(awk '$9=="MATCH"' "$R" | wc -l)/$(awk '$9=="DIFFER"' "$R" | wc -l)/$rem" "35/11/0"
agree=0; for L in $(awk '{print $1}' "$R"); do f=$(awk -F'\t' '$1!=""' "$W/$L.fwd_miss" | wc -l); b=$(awk -F'\t' '$1!=""' "$W/$L.bwd_extra" | wc -l); l1=MATCH; [ "$f" -ne 0 ] || [ "$b" -ne 0 ] && l1=DIFFER; l2=$(awk -v L="$L" '$1==L{print $9}' "$R"); [ "$l1" = "$l2" ] && agree=$((agree+1)); done
chk "limbs agree once the header is normalized" "$agree" 46

chk "PREDICTION T1 as written: FORWARD holds for 46 of 46 (catalogs with no forward miss, header included)" "$(awk '$4==0' "$R" | wc -l)" 46
chk "PREDICTION T2 as written: BACKWARD holds for 46 of 46 (catalogs with no backward extra, header included)" "$(awk '$5==0' "$R" | wc -l)" 46
chk "PREDICTION T5 as written: the two limbs agree on every catalog (raw verdicts)" "$(awk '$6==$9' "$R" | wc -l)" 46
echo "NOT RUN YET: T3 and T4 (printf codes); this VERDICT covers forward and backward only"
echo "VERDICT checks=$n failed=$bad"
