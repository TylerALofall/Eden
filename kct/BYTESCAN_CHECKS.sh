# NOTE 101 - THE TUNNEL MAP v1.2 | KCT LIB | test equipment (host bash, A-41): the checks behind kct/BYTESCAN_GNU.txt; paths are the cutter session's scratchpad; each check prints the value it compared. P4 and P5 carried no number, so they are reported, not scored.
set -u
export LC_ALL=C
S=/tmp/claude-0/-home-user-Shakti-No-Dream-WithOut-The-Team/6c6f0ae9-8e35-5226-b4a9-359600d1f32c/scratchpad
Q=$S/quarantine
H=$S/pkg_kct/hypervision
PER=$Q/bytescan_perfile.txt
HITS=$Q/bytescan_hits.txt
n=0; bad=0
chk() { n=$((n+1)); if [ "$2" = "$3" ]; then echo "PASS C$n $1 [$2]"; else echo "FAIL C$n $1 [got $2, want $3]"; bad=$((bad+1)); fi; }

head -n "$(wc -l < "$S/bytescan_as_logged.txt")" "$H/kct/BYTESCAN_GNU.txt" | cmp -s - "$S/bytescan_as_logged.txt"
chk "record header unchanged since its PREDICT log line (cmp exit)" "$?" 0

pr=$S/probes/bytes_probe.txt
pc=$(grep -a -c -P '[\x00-\x08\x0E-\x1F\x7F]' "$pr"); pb=$(grep -a -o -P '\xE2\x80[\xAA-\xAE]|\xE2\x81[\xA6-\xA9]|\xE2\x80[\x8E\x8F]|\xD8\x9C' "$pr" | wc -l)
pz=$(grep -a -o -P '\xE2\x80[\x8B-\x8D]|\xE2\x81\xA0|\xEF\xBB\xBF' "$pr" | wc -l); pn=$(grep -a -c -P '[\x80-\xFF]' "$pr")
chk "patterns still find the probe: control lines / bidi / zero-width / non-ASCII lines" "$pc/$pb/$pz/$pn" "2/3/2/6"

chk "per-file rows: all / coreutils / glibc" "$(wc -l < "$PER")/$(grep -c '^coreutils-9.12 ' "$PER")/$(grep -c '^glibc-2.44 ' "$PER")" "24842/3895/20947"
k1=$(awk '$1=="coreutils-9.12"{c[$3]++} END{print c["C"]+0 "/" c["BUILD"]+0 "/" c["OTHER"]+0}' "$PER")
k2=$(awk '$1=="glibc-2.44"{c[$3]++} END{print c["C"]+0 "/" c["BUILD"]+0 "/" c["OTHER"]+0}' "$PER")
chk "kinds coreutils C/BUILD/OTHER (same as the record's find counts)" "$k1" "1862/1448/585"
chk "kinds glibc C/BUILD/OTHER" "$k2" "17146/648/3153"
chk "bidi: per-file sum == hit rows" "$(awk '{s+=$5} END{print s+0}' "$PER")" "$(grep -c ' BIDI ' "$HITS")"
chk "zero-width: per-file sum == hit rows" "$(awk '{s+=$6} END{print s+0}' "$PER")" "$(grep -c ' ZERO_WIDTH ' "$HITS")"
chk "every per-file row has 7 fields (no broken path)" "$(awk 'NF!=7' "$PER" | wc -l)" 0

p1=$(awk '($3=="C"||$3=="BUILD") && $5>0' "$PER" | wc -l)
chk "PREDICTION P1: C or build files holding a direction-flipping character" "$p1" 0
p2=$(awk '$3=="C" && $6>0' "$PER" | wc -l)
chk "PREDICTION P2: C or assembly files holding an invisible character" "$p2" 0
p3=$(awk '$3=="C" && $4>0' "$PER" | wc -l)
few=no; [ "$p3" -lt 10 ] && few=yes
chk "PREDICTION P3: fewer than 10 C or assembly files with raw control bytes ($p3)" "$few" yes
echo "REPORTED, NOT SCORED: P4 files with any non-ASCII byte: $(awk '$7>0' "$PER" | wc -l); P5 OTHER files with control bytes: $(awk '$3=="OTHER" && $4>0' "$PER" | wc -l)"
echo "VERDICT checks=$n failed=$bad"
