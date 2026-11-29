# v1.1 (log 943): copies state/'s CONTENTS into each bench - v1.0 copied a link named state as a link, so through a
# trunk of links both benches were the real state folder.
# kct_check_bundle.sh v1.0 - check a bundle before handing it in, nobody reading it (Claude, 2026-11-29, log 940; the
# Architect: "you don't ever have to open it"). The shell only launches: it plays the next turn with our referee on two
# fresh benches from this clone's state/ and players/, with the bundle added, and puts the CShell's own files side by
# side in <new-folder>/VERDICT.txt. Nothing here decides a result; the game state and players/ are never written.
# usage: sh kct/team/tools/kct_check_bundle.sh /absolute/bundle.zip <player> /absolute/new-folder
#   the bundle goes in as players/"<player> 999.zip", the first spelling gather tries, so it is the copy that plays.
T=$(cd "$(dirname "$0")/../../.." && pwd) || exit 2
[ -f "${1:-}" ] && [ -n "${2:-}" ] && [ -n "${3:-}" ] || { echo "usage: sh kct_check_bundle.sh /absolute/bundle.zip <player> /absolute/new-folder"; exit 2; }
[ -e "$3" ] && { echo "refused: $3 exists - give a new folder"; exit 2; }
for b in 1 2; do
  mkdir -p "$3/bench$b/players" || exit 2
  mkdir -p "$3/bench$b/state" && cp -R "$T/state/." "$3/bench$b/state/" || exit 2
  cp "$T"/players/*.zip "$3/bench$b/players/" 2>/dev/null
  cp "$1" "$3/bench$b/players/$2 999.zip" || exit 2
  sh "$T/kct/team/tools/kct_referee.sh" "$3/bench$b/players" "$3/bench$b/state" > "$3/bench$b/REFEREE_OUT.txt" 2>&1
  echo "bench $b referee exit $?" >> "$3/EXITS.txt"
done
if diff -rq --no-dereference "$3/bench1/state" "$3/bench2/state" | grep -v '^Symbolic links' | grep -q .; then
  echo "BENCHES DIFFER - something in this turn is not deterministic" >> "$3/EXITS.txt"
else
  echo "benches the same bytes" >> "$3/EXITS.txt"
fi
S="$3/bench1/state"
n=$(grep -c '^turn' "$S/TURN_CHAIN.txt" 2>/dev/null)
p=$(printf '%05d' "${n:-0}")
cat "$3/EXITS.txt" "$S/GATHER_REPORT.txt" "$S/TURN${p}_SCOREBOARD.txt" "$S/TURN${p}_VIOLATIONS.txt" \
    "$S/TURN${p}_COIN_VIOLATIONS.txt" "$S/TURN_CHAIN.txt" > "$3/VERDICT.txt" 2>/dev/null
sed -n '/^ROWS/,$p' "$S/TURN${p}_LEDGER.txt" >> "$3/VERDICT.txt" 2>/dev/null
echo "VERDICT: $3/VERDICT.txt"
