# NOTE 101 - THE TUNNEL MAP v1.5 | CLAYFIELD | kct_turn.sh - ONE COMMAND PER TURN, ANY MODEL, NO MODEL'S HAND. The Architect:
# "NO MODEL MANUALLY DOES ANY OF THIS". Models only send their bundles; the Architect zips them as one; every bench runs this.
# usage:  sh <trunk>/kct/team/tools/kct_turn.sh /absolute/path/turn.zip /absolute/path/state-folder
#         sh <trunk>/kct/team/tools/kct_turn.sh finish /absolute/path/state-folder
# The state folder carries the shared world and the coin from turn to turn (POSITIONS.txt, PASS_<player>.cml.xml,
# EVENTS.txt, TURN_CHAIN.txt, build/) - use the same one every turn. The CShell (our C99 program, built by our compiler,
# with Gemini's renderer and counter inside) decides everything (kct/team/COIN_WIRING_DESIGN_1.txt):
#   turn    the world as before; each player's scripts/<name>.c and market.txt taken only from that player's own bundle;
#           it writes build/BUILD.sh
#   probes  writes build/RUN.sh: the five runs A B A B A of each build that may run, and the fresh runs of each accusation
#   coin    the scorekeeper: the event lines, Gemini's counter over every turn's events, the ledger, the scoreboard, the
#           coin violations and the coin receipt, chained after the world's line
# THE LAUNCHER (Option B, log 859): it makes the state folder and its build folder, links the zip, starts the CShell three
# times, and runs the two command lists the CShell wrote - our compiler chain, and the probe runs. Nothing else; it decides
# nothing.
# v1.4 (kct/team/HOSTING_DESIGN_1.txt, build item 1 - THE STATE FOLDER TRAVELS): the links to our library and menu are made
# again EVERY run, pointing at THIS machine's trunk, so a state folder carried to another machine - or a fresh clone that
# left the links out - plays on the same. Everything else a later turn needs is a real file in the state folder (a player's
# script build/kct/lib/kct_sub_<name>.c, its record build/<name>.r1, its program build/<name>_a.elf). A link never lands on
# a player's script: the run stops if any trunk library file is named kct_sub_ (none is).
# v1.5 (HOSTING_DESIGN_1 ADDENDUM 12, CShell 11): "finish" in place of the zip plays the rest of a turn already played -
# its build, probes, runs and coin - when a stop left it without its coin (the CShell's gather answers 4 then, and the
# referee calls this). The CShell still decides: probes and coin refuse unless the chain's last line is a turn line.
T=$(cd "$(dirname "$0")/../../.." && pwd) || exit 2
[ -n "${1:-}" ] && [ -n "${2:-}" ] || { echo "usage: sh kct_turn.sh /absolute/path/turn.zip /absolute/path/state-folder  (or: finish /absolute/path/state-folder)"; exit 2; }
for f in "$T"/kct/lib/kct_sub_*; do [ -e "$f" ] && { echo "a trunk library file is named kct_sub_ (it would cover a player's script): $f"; exit 2; }; done
mkdir -p "$2" && cd "$2" || exit 2
[ "$1" = finish ] || ln -sf "$1" turn.zip
mkdir -p build/kct/lib && ln -sfn "$T"/kct/lib/* build/kct/lib/ && ln -sfn "$T/kct/menu" build/kct/menu || exit 2
C="$T/kct/team/tools/kct_cshell"
if [ "$1" != finish ]; then printf 'turn turn.zip\n' | "$C" || exit 3; fi
(cd build && K="$T/kct/lane_fixed/kct_cc_lane" M="$T/layer5_m0/m0" H="$T/layer3_hex2_gen2/hex2_gen2" sh BUILD.sh) || exit 4
printf 'probes\n' | "$C" || exit 3
(cd build && sh RUN.sh) || exit 4
printf 'coin\n' | "$C" || exit 3
