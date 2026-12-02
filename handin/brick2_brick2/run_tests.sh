#!/bin/sh
# run_tests.sh - brick 2 proofs P2-P16 (PREDICT.txt). Host shell as eyes only: it
# runs our programs, cmp, sha256sum, xmllint and grep and prints what they say. It
# makes test folders (mkdir) and planted foes in COPIES (cp, sed, head, printf) -
# test fixtures only, said in PREDICT.txt. The store is sealed by brick 1's program;
# every out file is written by kct_recall itself.
# Usage: sh run_tests.sh <program> <program b> <brick 1 program> <hand-in folder> <new bench folder>
# Run from the Eden root. P17 = this script run twice into two benches, the logs compared.
P=$1; PB=$2; C1=$3; H=$4; B=$5
F=$H/fixtures; X=$H/expect
if [ -e "$B" ]; then echo "bench $B exists - refused"; exit 2; fi
mkdir "$B"
run() { echo "\$ $*"; "$@"; echo "exit $?"; }
W=$F/words.txt
ST=$B/store; mkdir "$ST"
echo "== P2 seal d1..d5 with brick 1, verify"
for n in 1 2 3 4 5; do run "$C1" seal "$ST" "$F/d$n.cml.xml"; done
run "$C1" verify "$ST"
run cat "$ST/CHAIN.txt"
echo "== P3 N 10"
run "$P" "$ST" "$W" 10 "$B/all"
run cmp "$B/all" "$X/out_all.cml.xml"
echo "== P4 a second run"
run "$P" "$ST" "$W" 10 "$B/all2"
run cmp "$B/all" "$B/all2"
echo "== P5 N larger than the store"
run "$P" "$ST" "$W" 99999999 "$B/big"
run cmp "$B/big" "$X/out_all.cml.xml"
echo "== P6 N 2 and N 3"
run "$P" "$ST" "$W" 2 "$B/two"
run cmp "$B/two" "$X/out_2.cml.xml"
run "$P" "$ST" "$W" 3 "$B/three"
run cmp "$B/three" "$X/out_3.cml.xml"
echo "== P8 build b"
run "$PB" "$ST" "$W" 10 "$B/allb"
run cmp "$B/all" "$B/allb"
echo "== P9 foe 1: cold -> COLD in capsule 2"
cp -r "$ST" "$B/T1"
sed -i 's/a cold river/a COLD river/' "$B/T1/capsule_00000002.cml.xml"
run cmp "$B/T1/capsule_00000002.cml.xml" "$ST/capsule_00000002.cml.xml"
run "$C1" verify "$B/T1"
run "$P" "$B/T1" "$W" 10 "$B/t1out"
run test -e "$B/t1out"
echo "== P10 foe 2: one hex digit of CHAIN line 3's third field"
cp -r "$ST" "$B/T2"
c=$(sed -n 3p "$ST/CHAIN.txt" | cut -c75)
if [ "$c" = 0 ]; then n=1; else n=0; fi
sed -i "3s/^\(.\{74\}\)./\1$n/" "$B/T2/CHAIN.txt"
run cmp "$B/T2/CHAIN.txt" "$ST/CHAIN.txt"
run "$C1" verify "$B/T2"
run "$P" "$B/T2" "$W" 10 "$B/t2out"
run test -e "$B/t2out"
echo "== P11 no CHAIN, empty CHAIN"
mkdir "$B/N"
run "$P" "$B/N" "$W" 10 "$B/nout"
run test -e "$B/nout"
mkdir "$B/Z"
: > "$B/Z/CHAIN.txt"
run "$P" "$B/Z" "$W" 10 "$B/zout"
run cmp "$B/zout" "$X/out_empty.cml.xml"
echo "== P12 the known limit: line 5 and capsule 5 taken off"
mkdir "$B/T5"
for n in 1 2 3 4; do cp "$ST/capsule_0000000$n.cml.xml" "$B/T5/"; done
head -n 4 "$ST/CHAIN.txt" > "$B/T5/CHAIN.txt"
run "$P" "$B/T5" "$W" 10 "$B/t5out"
run cmp "$B/t5out" "$X/out_trunc.cml.xml"
echo "== P13 the empty words file"
run "$P" "$ST" "$F/w0_empty.txt" 10 "$B/w0out"
run cmp "$B/w0out" "$X/out_empty.cml.xml"
echo "== P14 bad words files"
# wb5 holds a byte above 126, so it is made here on the bench, never shipped (house 7-bit rule).
printf 'red\ncaf\303\251\n' > "$B/wb5_not_7bit.txt"
for w in "$F/wb1_blank_line.txt" "$F/wb2_tab.txt" "$F/wb3_no_end_byte.txt" "$F/wb4_space.txt" "$B/wb5_not_7bit.txt" "$B/no_such_words.txt"; do
  run "$P" "$ST" "$w" 10 "$B/wbout"
  run test -e "$B/wbout"
done
echo "== P15 out already exists"
run "$P" "$ST" "$W" 10 "$B/all"
run cmp "$B/all" "$X/out_all.cml.xml"
echo "== P16 usage"
run "$P"
run "$P" "$ST" "$W" 10
run "$P" "$ST" "$W" 0 "$B/u0"
run "$P" "$ST" "$W" x "$B/ux"
run "$P" "$ST" "$W" 123456789 "$B/u9"
echo "== P7 xmllint and 7-bit on every out file"
run xmllint --noout "$B/all" "$B/all2" "$B/big" "$B/two" "$B/three" "$B/allb" "$B/zout" "$B/t5out" "$B/w0out"
run grep -lP '[^\x0a\x20-\x7e]' "$B/all" "$B/all2" "$B/big" "$B/two" "$B/three" "$B/allb" "$B/zout" "$B/t5out" "$B/w0out"
echo "== done"
