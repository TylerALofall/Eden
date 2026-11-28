# NOTE 101 - THE TUNNEL MAP v1.2 | KCT | ECHO_EXTRA_GNU94: the captain's extra echo cases beyond Astra's table - the oracle is GNU's own echo binary, not the captain's expectations (host bash, A-41: EYES ONLY - test equipment)
# Run from the hypervision root:  bash kct/round17/ECHO_EXTRA_GNU94.sh REFERENCE CANDIDATE   (REFERENCE: a GNU coreutils 9.4 echo)
# Each case runs both binaries the same way (file capture; drained pipe; > /dev/full) and compares stdout bytes and status.
R=$1
K=$2
[ -x "$R" ] && [ -x "$K" ] || { echo "usage: bash kct/round17/ECHO_EXTRA_GNU94.sh REFERENCE CANDIDATE"; exit 2; }
T=$(mktemp -d) || exit 1
rows=0
bad=0
setargs() {
  A=()
  [ "$1" = "-" ] && return
  IFS=, read -r -a parts <<< "$1"
  for p in "${parts[@]}"; do
    if [ "$p" = "~" ]; then A+=(""); else printf -v v '%b' "$(printf '%s' "$p" | sed 's/../\\x&/g')"; A+=("$v"); fi
  done
}
both() {
  env -u POSIXLY_CORRECT LC_ALL=C "$R" "${A[@]}" > $T/r < /dev/null 2>/dev/null; rs=$?
  env -u POSIXLY_CORRECT LC_ALL=C "$K" "${A[@]}" > $T/k < /dev/null 2>/dev/null; ks=$?
  env -u POSIXLY_CORRECT LC_ALL=C "$R" "${A[@]}" < /dev/null 2>/dev/null | cat > $T/rp; rps=${PIPESTATUS[0]}
  env -u POSIXLY_CORRECT LC_ALL=C "$K" "${A[@]}" < /dev/null 2>/dev/null | cat > $T/kp; kps=${PIPESTATUS[0]}
  env -u POSIXLY_CORRECT LC_ALL=C "$R" "${A[@]}" > /dev/full < /dev/null 2>/dev/null; rf=$?
  env -u POSIXLY_CORRECT LC_ALL=C "$K" "${A[@]}" > /dev/full < /dev/null 2>/dev/null; kf=$?
  rows=$((rows + 1))
  if cmp -s $T/r $T/k && cmp -s $T/rp $T/kp && [ "$rs $rps $rf" = "$ks $kps $kf" ]; then echo "SAME $1 bytes=$(wc -c < $T/r | tr -d ' ') status=$rs pipe=$rps full=$rf"; else bad=$((bad + 1)); echo "DIFF $1 gnu=$(od -An -tx1 $T/r | tr -d ' \n' | cut -c1-80) status=$rs/$rps/$rf kct=$(od -An -tx1 $T/k | tr -d ' \n' | cut -c1-80) status=$ks/$kps/$kf"; fi
}
while read id ops; do setargs "$ops"; both "$id"; done <<'EOF'
X01 2d65,5c78
X02 2d65,5c7834
X03 2d65,5c786667
X04 2d65,5c30
X05 2d65,5c3031323334
X06 2d65,5c30303038
X07 2d65,5c
X08 2d65,5c5c
X09 2d65,615c
X10 2d65,5c31
X11 2d65,5c7834315c783432
X12 2d6e,2d65,5c63
X13 2d6e45,5c74
X14 2d6545,5c74
X15 2d4565,5c74
X16 2d6e,2d65,2d78
X17 2d6e,2d
X18 2d6e6e,2d6565,5c6e
X19 2d65,~
X20 2d65,~,~
X21 2d2d
X22 2d656e2d,61
X23 2d6e65,61,625c6363,64
X24 2d65,5c7866665c783830
X25 2d65,5c655c45
X26 2d6e,2d2d68656c70
X27 2d65,5c305c305c30
X28 2d45,2d6e,5c63
X29 2d65,5c7830
X30 2d65,5c3037
X31 2d65,2d6e,5c7835635c783633
X32 2d65,5c5c63
X33 2d65,5c41,5c7a,5c5a
X34 2d65,5c785c7841
X35 2d,~,2d
X36 2d65,5c3132
X37 2d65,5c313233
X38 2d65,5c31323334
X39 2d65,5c3138
X40 2d65,5c343030
X41 2d65,5c373737
X42 2d65,5c38,5c39
EOF
printf -v a '%*s' 65535 ''; a=${a// /A}; A=("$a"); both "B1-65535-A's-plus-LF-fills-the-out-buffer-exactly"
A=("${a}A"); both "B2-65536-A's"
printf -v b '%*s' 10000 ''; b=${b// /B}; A=(); for i in $(seq 20); do A+=("$b"); done; both "B3-20-arguments-of-10000-B's"
printf -v c '%*s' 30000 ''; c=${c// /@}; c=${c//@/\\x41}; A=("-e" "$c" "$c" "$c"); both "B4-e-three-arguments-of-30000-escapes-x41"
A=(); for i in $(seq 1000); do A+=(""); done; both "B5-1000-empty-arguments"
A=("-n" "$a" "$a"); both "B6-n-two-65535-A-arguments"
rm -rf "$T"
echo "VERDICT rows=$rows diffs=$bad"
