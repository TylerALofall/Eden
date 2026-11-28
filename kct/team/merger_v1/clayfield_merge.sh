# NOTE 101 - THE TUNNEL MAP v1.2 | CLAYFIELD | clayfield_merge.sh v1 - THE MERGER (rule book 7.6, AM-2). BY: Claude.
# A RUNNER: it only runs the team's tools and files what they print. KCT decides what compiles; Sol's event observer and
# the pinned counter core decide the coin; the kit's turn_combine draws the world; kct_clay_mover (KCT) moves characters.
# usage: bash clayfield_merge.sh <turn.zip> <state dir> <FREEZE_1 dir> <turn kit dir> <Sol_Autocount dir>   (absolute paths)
# One call = one turn. Everything is filed under <state>/turns/turn_NNN/; the ledger is cumulative (the running total).
set -u
export LC_ALL=C
ZIP=$1; STATE=$2; FREEZE=$3; KIT=$4; SOL=$5
HERE=$(cd "$(dirname "$0")" && pwd)
LANE=$FREEZE/lane_fixed/kct_cc_lane; M0=$FREEZE/hypervision/layer5_m0/m0; HX=$FREEZE/hypervision/layer3_hex2_gen2/hex2_gen2
PLAYERS="gemini:Gemini opus:Opus kimi:Kimi sol:Sol astra:Astra"
mkdir -p "$STATE/captures" "$STATE/passes" "$STATE/turns" "$STATE/tools"
touch "$STATE/INTENTS_ALL.txt" "$STATE/positions.txt" "$STATE/TURN_CHAIN.txt"

# --- the team's tools, built once -----------------------------------------------------------------------------------
TL=$STATE/tools
if [ ! -x "$TL/sol-autocount" ]; then
  (cd "$SOL" && cc -std=c99 -O2 @Sol_Autocount.manifest.txt -o "$TL/sol-autocount") || { echo "MERGE_VERDICT: FAIL building sol-autocount"; exit 1; }
  (cd "$SOL" && cc -std=c99 -O2 -Igemini/kct/lib gemini/src/kct_autocount_core.c witness/counter_cli.c -o "$TL/autocount") || { echo "MERGE_VERDICT: FAIL building autocount"; exit 1; }
  g++ -std=c++17 -O2 -Wall -Wextra -Werror "$KIT/src/turn_combine.cpp" -o "$TL/turn_combine" || { echo "MERGE_VERDICT: FAIL building turn_combine"; exit 1; }
  (cd "$FREEZE/hypervision" && "$LANE" < "$HERE/kct_clay_mover.c" > "$TL/mover.m1" && "$M0" < "$TL/mover.m1" > "$TL/mover.hex2" && "$HX" < "$TL/mover.hex2" > "$TL/mover.elf") || { echo "MERGE_VERDICT: FAIL building the KCT mover"; exit 1; }
  chmod +x "$TL/mover.elf"
  cp "$SOL/fixtures/probe.in" "$STATE/captures/probe.in"
fi
PROBE_H=$SOL/witness/shared_probe.c

# --- the turn folder --------------------------------------------------------------------------------------------------
N=$(( $(ls "$STATE/turns" | wc -l) + 1 )); TN=$(printf '%03d' "$N"); T=$STATE/turns/turn_$TN
mkdir -p "$T/inputs" "$T/logs" "$T/world"
V=$T/VIOLATIONS.txt; : > "$V"
viol() { echo "turn $TN | $1" >> "$V"; }
cp "$ZIP" "$T/inputs/turn.zip"
echo "turn zip sha256 $(sha256sum < "$ZIP" | cut -d' ' -f1)" > "$T/logs/inputs.txt"
if unzip -Z1 "$ZIP" | grep -qE '^/|(^|/)\.\.(/|$)'; then viol "ZIP REFUSED: an unsafe path"; echo "MERGE_VERDICT: REFUSED (unsafe path in the zip)"; exit 1; fi
mkdir -p "$T/inputs/bundles"; unzip -q "$ZIP" -d "$T/inputs/bundles"

# --- each player's bundle: only its own door ------------------------------------------------------------------------
: > "$T/intents_turn.txt"
for pn in $PLAYERS; do
  p=${pn%%:*}; NAME=${pn##*:}; d=$T/inputs/bundles/$p
  if [ ! -d "$d" ]; then echo "$NAME: no bundle this turn (passes)" >> "$T/logs/bundles.txt"; continue; fi
  echo "$NAME: bundle present, $(find "$d" -type f | wc -l) files" >> "$T/logs/bundles.txt"
  for f in "$d"/*.cml.xml; do
    [ -e "$f" ] || continue
    if [ "$(basename "$f")" != "$p.cml.xml" ]; then viol "$NAME: pass file $(basename "$f") is not $NAME's own - refused (constitution check C-3)"; continue; fi
    grep -n '<entity' "$f" | grep -v "maker=\"$NAME\"" | while read -r l; do viol "$NAME: entity line with another maker refused: ${l%%>*}>"; done
    grep -v '<entity' "$f" > "$STATE/passes/$p.cml.xml"; grep '<entity' "$f" | grep "maker=\"$NAME\"" >> "$STATE/passes/$p.cml.xml"
  done
  [ -f "$d/intents.txt" ] || continue
  grep -vE '^[[:space:]]*(#|$)' "$d/intents.txt" | while read -r verb who what rest; do
    if [ "$who" != "$NAME" ]; then viol "$NAME: intent '$verb $who $what' names another player - refused"; continue; fi
    case "$verb" in
      SUBMIT) if [ -f "$d/submissions/$what.c" ]; then echo "SUBMIT $who $what ${rest:-0}|$d/submissions/$what.c" >> "$T/intents_turn.txt"; else viol "$NAME: SUBMIT $what has no submissions/$what.c - refused"; fi ;;
      LIST)   echo "LIST $who $what $rest|" >> "$T/intents_turn.txt" ;;
      BUY|ACCUSE) echo "$verb $who $what|" >> "$T/intents_turn.txt" ;;
      *)      viol "$NAME: '$verb' is not supported by the counter yet (v1: SUBMIT LIST BUY ACCUSE) - refused" ;;
    esac
  done
done

# --- captures for this turn's records (Sol's capture contract, Replay.txt) -----------------------------------------
k=$(grep -cvE '^[[:space:]]*(#|$)' "$STATE/INTENTS_ALL.txt")
probe_pair() {   # $1 case dir; ELFs hex2.1.elf hex2.2.elf already there. NOTE: no bwrap on this bench - unsandboxed, empty env.
  cp "$STATE/captures/probe.in" "$1/probe.1.in"; cp "$STATE/captures/probe.in" "$1/probe.2.in"
  env -i timeout 4s "$1/hex2.1.elf" < "$1/probe.1.in" > "$1/probe.1.out" 2> "$1/probe.1.err"; printf '%d\n' "$?" > "$1/probe.1.exit"
  env -i timeout 4s "$1/hex2.2.elf" < "$1/probe.2.in" 2> "$1/probe.2.err" | cat > "$1/probe.2.out"; printf '%d\n' "${PIPESTATUS[0]}" > "$1/probe.2.exit"
}
while IFS='|' read -r rec src; do
  k=$((k + 1)); C=$STATE/captures/case-$(printf '%03d' "$k"); set -- $rec
  case "$1" in
    SUBMIT)
      mkdir -p "$C"; cp "$src" "$C/source.c"; cat "$C/source.c" "$PROBE_H" > "$C/unit.c"
      ok=0
      for n in 1 2; do
        (cd "$FREEZE/hypervision" && "$LANE" < "$C/unit.c" > "$C/lane.$n.m1" 2> "$C/lane.$n.err"); e=$?; printf '%d\n' "$e" > "$C/lane.$n.exit"; [ $e -eq 0 ] || continue
        "$M0" < "$C/lane.$n.m1" > "$C/m0.$n.hex2" 2> "$C/m0.$n.err"; e=$?; printf '%d\n' "$e" > "$C/m0.$n.exit"; [ $e -eq 0 ] || continue
        "$HX" < "$C/m0.$n.hex2" > "$C/hex2.$n.elf" 2> "$C/hex2.$n.err"; e=$?; printf '%d\n' "$e" > "$C/hex2.$n.exit"; [ $e -eq 0 ] || continue
        chmod +x "$C/hex2.$n.elf"; ok=$((ok + 1))
      done
      [ $ok -eq 2 ] && probe_pair "$C"
      [ $ok -eq 2 ] || viol "$2: SUBMIT $3 did not build twice through the frozen KCT lane (case-$(printf '%03d' "$k"); the counter applies the tax)" ;;
    ACCUSE)
      tgt=$(awk -v w="$3" '$1 == "SUBMIT" && $3 == w { n = NR } END { print n }' "$STATE/INTENTS_ALL.txt")
      mkdir -p "$C"
      if [ -n "$tgt" ] && [ -f "$STATE/captures/case-$(printf '%03d' "$tgt")/hex2.1.elf" ]; then
        cp "$STATE/captures/case-$(printf '%03d' "$tgt")/hex2.1.elf" "$STATE/captures/case-$(printf '%03d' "$tgt")/hex2.2.elf" "$C/"; probe_pair "$C"
      else viol "$2: ACCUSE $3 - no built entity of that name to rerun"; fi ;;
  esac
  echo "${rec}" >> "$STATE/INTENTS_ALL.txt"
done < "$T/intents_turn.txt"

# --- the count: all turns' records -> events -> ledger (the running total) -------------------------------------------
"$TL/sol-autocount" "$STATE/INTENTS_ALL.txt" "$STATE/captures" > "$T/EVENTS.txt" 2> "$T/logs/observer.err"; oe=$?
"$TL/autocount" "$T/EVENTS.txt" > "$T/LEDGER.txt" 2> "$T/logs/counter.err"; ce=$?
echo "observer exit $oe, counter exit $ce" > "$T/logs/count.txt"
[ $oe -eq 0 ] || viol "THE OBSERVER REFUSED the records (exit $oe): $(head -n 1 "$T/logs/observer.err")"
[ $ce -eq 0 ] || viol "THE COUNTER REFUSED the events (exit $ce): $(head -n 1 "$T/logs/counter.err")"
# The ledger is cumulative: file only the counted events whose SEQ is new since the last turn.
PSEQ=0; [ "$N" -gt 1 ] && PSEQ=$(grep -o 'SEQ=[0-9]*' "$STATE/turns/turn_$(printf '%03d' $((N - 1)))/LEDGER.txt" | cut -d= -f2 | sort -n | tail -n 1); [ -n "$PSEQ" ] || PSEQ=0
grep -E 'EVENT=(FINE|REFUSE|WRONG|TAX)' "$T/LEDGER.txt" | sed 's/^ *//' | while read -r l; do s=$(echo "$l" | sed -n 's/^SEQ=\([0-9]*\).*/\1/p'); [ "${s:-0}" -gt "$PSEQ" ] && viol "COUNTED: $l"; done
# The counter drops a BUY it cannot honour (buyer short of coin, not listed, own entity, already bought) without a line.
cut -d'|' -f1 "$T/intents_turn.txt" | awk '$1 == "BUY" { print $2, $3 }' | while read -r who what; do
  grep -q "ACTOR=$who " <(grep -E 'MARKET_S' "$T/LEDGER.txt") || viol "$who: BUY $what - no sale recorded by the counter (short of coin, not listed, own entity, or already bought)"
done

# --- the world: move the characters, then merge ----------------------------------------------------------------------
W=$T/world/kit; mkdir -p "$W/passes" "$W/prototypes"; cp "$KIT"/prototypes/* "$W/prototypes/"; cp "$KIT/passes/tyler_weather.cml.xml" "$W/passes/"
: > "$T/world/move_in.txt"
for pn in $PLAYERS; do
  p=${pn%%:*}; f=$STATE/passes/$p.cml.xml; [ -f "$f" ] || continue
  line=$(grep 'kind="character"' "$f" | head -n 1); [ -n "$line" ] || continue
  wx=$(echo "$line" | sed -n 's/.* x="\([0-9]*\)".*/\1/p'); wy=$(echo "$line" | sed -n 's/.* y="\([0-9]*\)".*/\1/p')
  now=$(awk -v p="$p" '$1 == p { print $2, $3 }' "$STATE/positions.txt"); [ -n "$now" ] || now="$wx $wy"
  echo "$p $now $wx $wy" >> "$T/world/move_in.txt"
done
"$TL/mover.elf" < "$T/world/move_in.txt" > "$T/world/moved.txt"; me=$?; echo "mover exit $me" >> "$T/logs/count.txt"
[ $me -eq 0 ] || viol "THE MOVER REFUSED its input (exit $me)"
cp "$T/world/moved.txt" "$STATE/positions.txt"
for pn in $PLAYERS; do
  p=${pn%%:*}; f=$STATE/passes/$p.cml.xml; [ -f "$f" ] || continue
  xy=$(awk -v p="$p" '$1 == p { print $2, $3 }' "$T/world/moved.txt")
  if [ -n "$xy" ]; then set -- $xy; sed '/kind="character"/ { s/ x="[0-9]*"/ x="'"$1"'"/; s/ y="[0-9]*"/ y="'"$2"'"/ }' "$f" > "$W/passes/$p.cml.xml"; else cp "$f" "$W/passes/$p.cml.xml"; fi
done
for pn in $PLAYERS; do p=${pn%%:*}; [ -f "$W/passes/$p.cml.xml" ] || printf '<!-- %s has sent no pass yet -->\n' "$p" > "$W/passes/$p.cml.xml"; done
mkdir -p "$T/world/out" "$T/world/out2"
"$TL/turn_combine" "$W" "$T/LEDGER.txt" "$T/world/out" > "$T/logs/combine.txt" 2>&1; we=$?
"$TL/turn_combine" "$W" "$T/LEDGER.txt" "$T/world/out2" > /dev/null 2>&1
same=0; for f in MERGED_WORLD.cml.xml SHAPE_STORE.cml.xml MINIMAP.txt BANK_AND_MARKET.txt clayfield_turn_viewer.html; do cmp -s "$T/world/out/$f" "$T/world/out2/$f" || same=1; done; rm -rf "$T/world/out2"
echo "turn_combine exit $we, two merges identical: $([ $same -eq 0 ] && echo yes || echo NO)" >> "$T/logs/count.txt"
grep -iE 'refus' "$T/logs/combine.txt" | while read -r l; do viol "WORLD: $l"; done

# --- the scoreboard: the running total, and what changed this turn ---------------------------------------------------
PREV=""; [ "$N" -gt 1 ] && PREV=$STATE/turns/turn_$(printf '%03d' $((N - 1)))/SCOREBOARD.txt
{ echo "CLAYFIELD SCOREBOARD - after turn $TN (running total; 100 copper = 1 silver, 100 silver = 1 gold)"
  sed -n '/^WALLETS:/,/^[^ ]/p' "$T/LEDGER.txt" | grep '^  ' | sed 's/^ *//'
  grep -m1 'treasury=' "$T/LEDGER.txt" | sed 's/^# */TEAM BANK: /'
  echo "CHARACTERS (moved by kct_clay_mover, at most 40 ft per axis per turn):"; sed 's/^/  /' "$T/world/moved.txt"
  echo "VIOLATIONS this turn: $(grep -c '' "$V")"
  [ -n "$PREV" ] && { echo "CHANGED SINCE TURN $(printf '%03d' $((N - 1))):"; diff <(grep -E '^(Gemini|Opus|Kimi|Sol|Astra) ' "$PREV") <(sed -n '/^WALLETS:/,/^[^ ]/p' "$T/LEDGER.txt" | grep '^  ' | sed 's/^ *//') | grep '^>' | sed 's/^> /  /'; }
} > "$T/SCOREBOARD.txt"

# --- file it away: the receipt, chained ------------------------------------------------------------------------------
(cd "$T" && sha256sum EVENTS.txt LEDGER.txt SCOREBOARD.txt VIOLATIONS.txt world/moved.txt world/out/MERGED_WORLD.cml.xml world/out/BANK_AND_MARKET.txt > TURN_RECEIPT.sha256)
r=$(sha256sum < "$T/TURN_RECEIPT.sha256" | cut -d' ' -f1); prev=$(tail -n 1 "$STATE/TURN_CHAIN.txt" | awk '{print $4}'); [ -n "$prev" ] || prev=none
c=$(printf '%s %s' "$prev" "$r" | sha256sum | cut -d' ' -f1); echo "turn $TN receipt $r $c" >> "$STATE/TURN_CHAIN.txt"
cat "$T/SCOREBOARD.txt"
echo "MERGE_VERDICT: $([ $oe -eq 0 ] && [ $ce -eq 0 ] && [ $we -eq 0 ] && [ $me -eq 0 ] && [ $same -eq 0 ] && echo PASS || echo CHECK) turn=$TN receipt=$r chain=$c"
