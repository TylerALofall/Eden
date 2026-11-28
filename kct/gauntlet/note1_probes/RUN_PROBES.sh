# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | GAUNTLET DESIGN NOTE 1, section 4: the probes behind it (host bash, A-41: EYES ONLY - test equipment; it records exit codes, it decides nothing)
# Run from the hypervision root:  bash kct/gauntlet/note1_probes/RUN_PROBES.sh [probe folder, default kct/gauntlet/note1_probes]
# Each probe goes through stage 1.5's kct_cc; m0 runs only if kct_cc exits 0, hex2 only if m0 exits 0 ("-" = not run).
# fn = the number of ":fn_" lines in kct_cc's output (functions actually compiled). msg = kct_cc's first message line.
# The output as first run is kept in each probe folder: RUN_PROBES_FIRST_RUN.txt.
K=./kct/cc/stage1_5/kct_cc
D=${1:-kct/gauntlet/note1_probes}
T=$(mktemp -d) || exit 1
for f in $(cd $D && ls *.c | LC_ALL=C sort); do
  "$K" $D/$f > $T/o.m1 2> $T/e.txt 3>&- < /dev/null; r1=$?
  r2=-; r3=-
  if [ $r1 -eq 0 ]; then ./layer5_m0/m0 < $T/o.m1 > $T/o.hex 2> /dev/null; r2=$?; fi
  if [ "$r2" = "0" ]; then ./layer3_hex2_gen2/hex2_gen2 < $T/o.hex > $T/o.bin 2> /dev/null; r3=$?; fi
  n=$(grep -c '^:fn_' $T/o.m1)
  m=$(head -n 1 $T/e.txt | sed "s|$D/||; s|\"[^\"]*/note1_probes/|\"|")
  echo "$f kcc=$r1 m0=$r2 hex2=$r3 fn=$n msg=${m:--}"
done
rm -rf "$T"
