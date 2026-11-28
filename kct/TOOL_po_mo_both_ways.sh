# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): forward and backward, every coreutils 9.12 .po against its shipped .gmo, two limbs
# Limb 1 (the cutter's readers): TOOL_po_read.awk IN entries vs TOOL_mo_read.awk entries, compared with comm.
#   forward_miss = entries the .po requires that the .gmo lacks; backward_extra = .gmo entries the .po does not require.
# Limb 2 (GNU gettext 0.21, the outside oracle): msgunfmt(msgfmt(.po)) vs msgunfmt(.gmo), cmp.
# Output per catalog: lang po_in mo_entries forward_miss backward_extra limb1 gnu_msgfmt_rc gnu_cmp limb2
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
K=$S/pkg_kct/hypervision/kct
PO=$Q/src/coreutils-9.12/po
W=$Q/tr_work
OUT=$Q/tr_both_ways.txt
mkdir -p "$W"
: > "$OUT"
for g in "$PO"/*.gmo; do
  L=$(basename "$g" .gmo)
  p=$PO/$L.po
  awk -f "$K/TOOL_po_read.awk" "$p" > "$W/$L.po_all"
  awk -F'\t' '$1=="IN" {print $2 "\t" $3}' "$W/$L.po_all" | sort > "$W/$L.po_in"
  od -An -v -tu1 "$g" | awk -f "$K/TOOL_mo_read.awk" 2> "$W/$L.mo_counts" | sort > "$W/$L.mo_all"
  fm=$(comm -23 "$W/$L.po_in" "$W/$L.mo_all" | wc -l)
  be=$(comm -13 "$W/$L.po_in" "$W/$L.mo_all" | wc -l)
  comm -23 "$W/$L.po_in" "$W/$L.mo_all" > "$W/$L.fwd_miss"
  comm -13 "$W/$L.po_in" "$W/$L.mo_all" > "$W/$L.bwd_extra"
  l1=MATCH; [ "$fm" -ne 0 ] || [ "$be" -ne 0 ] && l1=DIFFER
  msgfmt -o "$W/$L.fresh.mo" "$p" 2> "$W/$L.msgfmt_err"; rc=$?
  msgunfmt "$W/$L.fresh.mo" > "$W/$L.un_fresh" 2> "$W/$L.un_fresh_err"
  msgunfmt "$g" > "$W/$L.un_gmo" 2> "$W/$L.un_gmo_err"
  cmp -s "$W/$L.un_fresh" "$W/$L.un_gmo"; c=$?
  l2=MATCH; [ "$c" -ne 0 ] && l2=DIFFER
  echo "$L $(wc -l < "$W/$L.po_in") $(wc -l < "$W/$L.mo_all") $fm $be $l1 $rc $c $l2" >> "$OUT"
done
wc -l < "$OUT"
