# NOTE 101 - THE TUNNEL MAP v1.1 | CLAYFIELD | kct_referee.sh - THE REFEREE'S ONE COMMAND (kct/team/HOSTING_DESIGN_1.txt
# ADDENDUM 5, build item 2). The Architect: "every 5 minutes if no one's gone skip it" (log 903).
# usage:  sh <trunk>/kct/team/tools/kct_referee.sh /absolute/path/players-folder /absolute/path/state-folder
# The players folder holds at most one bundle a player: <name>.zip for gemini opus kimi sol astra tyler. The CShell's
# gather decides everything: which bundles changed since they last played, whether each is a sound zip, and the turn zip
# GATHERED.zip made of those - or that no one has gone, and there is no turn. This launcher only links the players folder
# in, starts gather, and on its word either stops (no turn) or plays the turn with the one turn command. It decides
# nothing. Exit: 0 a turn played, or no turn (no one had gone, or only refused bundles changed); else what failed.
# v1.1 (HOSTING_DESIGN_1 ADDENDUM 12, CShell 11): gather's answer 4 - the last turn was played but stopped before its
# coin - finishes that turn (kct_turn.sh finish) and ends the tick; the next tick gathers as usual.
T=$(cd "$(dirname "$0")/../../.." && pwd) || exit 2
[ -n "${1:-}" ] && [ -n "${2:-}" ] || { echo "usage: sh kct_referee.sh /absolute/path/players-folder /absolute/path/state-folder"; exit 2; }
mkdir -p "$2" && cd "$2" || exit 2
ln -sfn "$1" players
printf 'gather\n' | "$T/kct/team/tools/kct_cshell"
r=$?
[ "$r" = 1 ] && exit 0
[ "$r" = 4 ] && { sh "$T/kct/team/tools/kct_turn.sh" finish "$2"; exit $?; }
[ "$r" = 0 ] || exit 3
sh "$T/kct/team/tools/kct_turn.sh" "$2/GATHERED.zip" "$2"
