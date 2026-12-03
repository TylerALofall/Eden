#!/bin/sh
# build.sh <bench> <source.c> <outdir> : frozen KCT chain only; prints the three exits
B=$1; SRC=$2; OUT=$3
mkdir "$OUT" || exit 9
cd "$B" || exit 9
kct/lane_fixed/kct_cc_lane < "$SRC" > "$OUT/a.M1" 2> "$OUT/cc.err"; e1=$?
layer5_m0/m0 < "$OUT/a.M1" > "$OUT/a.hex2" 2> "$OUT/m0.err"; e2=$?
layer3_hex2_gen2/hex2_gen2 < "$OUT/a.hex2" > "$OUT/a.elf" 2> "$OUT/hex2.err"; e3=$?
chmod 755 "$OUT/a.elf"
echo "BUILD $SRC -> $OUT lane=$e1 m0=$e2 hex2=$e3"
