#!/bin/bash
# Build each brick with the tools built from the seed (out/), from its own branch root, twice, cmp.
S=/tmp/claude-0/-home-user-eden/7b6bf42b-2748-5cf4-9e0f-f85ad49c1fcf/scratchpad/fullbuild
O=$S/out; B=$S/bricks; R=$O/RESULTS.txt
mkdir -p "$B"
rec() { echo "$*" >> "$R"; echo "$*"; }
cd $S/eden
for br in shakti-loop-bricks handin-brick1 handin-brick2 handin-brick3-2 handin-brick5; do
  [ -d "$B/wt_$br" ] || git worktree add -q --detach "$B/wt_$br" origin/claude/$br
done
build() {   # name root src
  name=$1; root=$2; src=$3
  for run in a b; do
    (cd "$root" && $O/lane < "$src" > "$B/$name.$run.M1" 2> "$B/$name.$run.err1"); e1=$?
    $O/m0 < "$B/$name.$run.M1" > "$B/$name.$run.hex2" 2> "$B/$name.$run.err2"; e2=$?
    $O/hex2_gen2 < "$B/$name.$run.hex2" > "$B/$name.$run" 2> "$B/$name.$run.err3"; e3=$?
    eval "c_$run=\"$e1 $e2 $e3\""
  done
  cmp -s "$B/$name.a" "$B/$name.b"; tw=$?
  ss=$(sha256sum < "$root/$src" | cut -c1-64)
  ps=$(sha256sum < "$B/$name.a" | cut -c1-64)
  ok=PASS; for c in $c_a $c_b; do [ "$c" = 0 ] || ok=FAIL; done; [ $tw = 0 ] || ok=FAIL
  err=$(cat "$B/$name.a.err1" "$B/$name.a.err2" "$B/$name.a.err3" | grep -v "our atom" | head -c 160 | tr '\n' ' ')
  rec "$name | $ok | exits a: $c_a b: $c_b | twice cmp $tw | src $src $ss | prog $ps | size $(stat -c %s "$B/$name.a") | err: $err"
}
W=$B/wt_shakti-loop-bricks
build B1_landed_brick3   $W kct/shakti/loop/brick3/kct_counts.c
build B2_landed_brick3_2 $W kct/shakti/loop/brick3_2/kct_counts.c
build B3_landed_brick4   $W kct/shakti/loop/brick4/kct_mathcheck.c
build H1_handin_brick1   $B/wt_handin-brick1   handin/brick1_brick1/kct_capsule.c
build H2_handin_brick2   $B/wt_handin-brick2   handin/brick2_brick2/kct_recall.c
build H3_handin_brick3_2 $B/wt_handin-brick3-2 handin/brick3_brick3_2/kct_counts.c
build H4_handin_brick5   $B/wt_handin-brick5   handin/brick5_brick5/kct_selfplay.c
