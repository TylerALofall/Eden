#!/bin/bash
# Full chain from the seed. Run from the clone root. Every step twice (a, b), cmp, sha256, stored-file cmp.
# Does not fix anything: a failed step is recorded and the next independent step goes on.
O=$1        # absolute out folder (must not exist)
mkdir "$O" || exit 9
R=$O/RESULTS.txt
rec() { echo "$*" >> "$R"; echo "$*"; }
# one step: name, stored file, out name, then the command as a string using $IN tools
step() {
  name=$1; stored=$2; outname=$3; cmd=$4
  for run in a b; do
    eval "$cmd" > "$O/$outname.$run" 2> "$O/$outname.$run.err"
    codes="${PIPESTATUS[*]}"
    eval "codes_$run=\"\$codes\""
  done
  cmp -s "$O/$outname.a" "$O/$outname.b"; twice=$?
  cmp -s "$O/$outname.a" "$stored"; same=$?
  sha=$(sha256sum < "$O/$outname.a" | cut -c1-64)
  err=$(head -c 160 "$O/$outname.a.err" | tr '\n' ' ')
  ok=PASS
  for c in $codes_a $codes_b; do [ "$c" = 0 ] || ok=FAIL; done
  [ $twice = 0 ] || ok=FAIL; [ $same = 0 ] || ok=FAIL
  [ $ok = PASS ] && { chmod +x "$O/$outname.a"; ln -s "$outname.a" "$O/$outname"; }
  rec "$name | $ok | exits a: $codes_a b: $codes_b | twice cmp $twice | == $stored cmp $same | sha256 $sha | size $(stat -c %s "$O/$outname.a") | err: $err"
}
step C1  layer01_seed/seed            seed      "./layer01_seed/seed < layer01_seed/seed.hex0"
step C2  layer01_seed/seed            seed2     "$O/seed < layer01_seed/seed.hex0"
step C3  layer2_hex1/hex1             hex1      "$O/seed < layer2_hex1/hex1.hex0"
step C4  layer2_hex1/hex1             hex1b     "$O/hex1 < layer2_hex1/hex1.hex0"
step C5  layer3_hex2/hex2             hex2      "$O/hex1 < layer3_hex2/hex2.hex1"
step C6  layer3_hex2/hex2             hex2b     "$O/hex2 < layer3_hex2/hex2.hex1"
step C7  layer3_hex2_gen2/hex2_gen2   hex2_gen2 "$O/hex1 < layer3_hex2_gen2/hex2_gen2.hex1"
step C8  layer4_catm/catm             catm      "$O/hex2 < layer4_catm/catm.hex2"
step C9  layer5_m0/m0                 m0        "$O/hex2 < layer5_m0/m0.hex2"
step C10 layer5_m0/m0                 m0b       "$O/m0 < layer5_m0/m0.hex2 | $O/hex2"
step C11 layer6_m2/cc0                cc0       "$O/m0 < layer6_m2/cc0.m0 | $O/hex2"
step C12 layer6_m2/m2                 m2        "$O/cc0 < layer6_m2/M2.c | $O/m0 | $O/hex2_gen2"
step C13 layer6_m2/m2                 m2b       "$O/m2 < layer6_m2/M2.c | $O/m0 | $O/hex2_gen2"
step C14 kct/lane_fixed/kct_cc_lane   lane      "$O/m2 < kct/lane_fixed/kct_cc_lane.c | $O/m0 | $O/hex2_gen2"
step C15 kct/lane_fixed/kct_cc_lane   laneb     "$O/lane < kct/lane_fixed/kct_cc_lane.c | $O/m0 | $O/hex2_gen2"
step SH1 kct/team/tools/kct_cshell    cshell    "$O/lane < kct/team/tools/kct_cshell_18.c | $O/m0 | $O/hex2_gen2"
