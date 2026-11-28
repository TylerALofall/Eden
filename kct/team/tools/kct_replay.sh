# NOTE 101 - THE TUNNEL MAP v1 | CLAYFIELD | kct_replay.sh - THE REPLAY CHECK (kct/team/HOSTING_DESIGN_1.txt ADDENDUM 7,
# build item 3): anyone replays a whole game from its first turn and compares the chain, so nobody has to trust the referee.
# usage:  sh <trunk>/kct/team/tools/kct_replay.sh /absolute/path/game-state-folder /absolute/path/NEW-folder
# The new folder must not exist yet (nothing is ever deleted). The launcher links the game in as original; the CShell's
# replay writes REPLAY.sh (the one turn command on each kept turn zip, in order), the launcher runs it, and the CShell's
# replayed compares the two chains line by line and writes REPLAY_REPORT.txt. It decides nothing. Use the same trunk the
# game was played with. Exit: 0 the replay is the game, byte for byte; 1 it differs (the report names where); else what
# failed.
T=$(cd "$(dirname "$0")/../../.." && pwd) || exit 2
[ -n "${1:-}" ] && [ -n "${2:-}" ] || { echo "usage: sh kct_replay.sh /absolute/path/game-state-folder /absolute/path/NEW-folder"; exit 2; }
[ -e "$2" ] && { echo "the replay folder must be new: $2"; exit 2; }
mkdir -p "$2" && cd "$2" || exit 2
ln -s "$1" original
C="$T/kct/team/tools/kct_cshell"
printf 'replay\n' | "$C" || exit 3
R="$2" L="$T/kct/team/tools/kct_turn.sh" sh REPLAY.sh || exit 4
printf 'replayed\n' | "$C"
