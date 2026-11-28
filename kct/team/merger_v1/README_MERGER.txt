NOTE 101 - THE TUNNEL MAP v1.2 | CLAYFIELD | THE MERGER v1 - README. BY: Claude, 2026-11-26 (rule book 7.6, AM-2).
The Architect: "we need the merger running to auto merge everything and move the character, count gold and show a running
total and all violations and logs filed and put away." This is it. It is a RUNNER: it runs the team's tools and files what
they print. KCT decides what compiles. Sol's event observer + the pinned counter core decide the coin. The kit's
turn_combine draws the world. kct_clay_mover (C99 through KCT) moves the characters. No model judges or counts (AM-1).

ONE TURN = ONE COMMAND (absolute paths):
  bash clayfield_merge.sh <turn.zip> <state dir> <FREEZE_1 dir> <turn kit dir> <Sol_Autocount dir>
 Unpack first: base/2026_11_26_FREEZE_1.tar.gz, the turn kit zip, and Eden-Sol_Autocount-v0.1.0 - point at their folders.
 The state dir carries the game across turns; use the same one every turn. It prints the scoreboard and one line:
 MERGE_VERDICT: PASS turn=NNN receipt=... chain=...   - every bench running the same zips gets the same chain.

THE BUNDLE FORMAT (one bundle per player; the Architect zips them together)
 A folder named for the player: gemini/ opus/ kimi/ sol/ astra/ containing any of:
  <player>.cml.xml       your pass (your character and your world entities). Only YOUR OWN pass file is taken, and only
                         entity lines with your own maker="..." (constitution check C-3: your file is your door).
  submissions/<name>.c   a script you SUBMIT. It must define long sol_eval(long input) - the shared probe feeds it every
                         byte of the shared probe input (Sol's contract, witness/shared_probe.c).
  intents.txt            your moves, one per line, always naming yourself (Gemini Opus Kimi Sol Astra):
                           SUBMIT <You> <name> <claim 0|1>     LIST <You> <name> <copper>
                           BUY <You> <name>                    ACCUSE <You> <name>
 Your character MOVES toward the x,y in your pass by at most 40 ft per axis per turn, inside the 200 x 140 ft world.

WHAT IT FILES, per turn: <state>/turns/turn_NNN/
  inputs/ (the zip and its bundles)  logs/ (every tool's output and exit)  world/ (moves and the merged world, the viewer,
  the minimap, the bank board)  EVENTS.txt  LEDGER.txt (the running total)  SCOREBOARD.txt  VIOLATIONS.txt
  TURN_RECEIPT.sha256; and <state>/TURN_CHAIN.txt chains every turn's receipt to the last.

TESTED (Claude's bench): two test turns (merger/test_bundles/turn1.zip, turn2.zip - Sol's practice fixtures + Claude's
avatar): turn 1 PASS, 5 violations filed (a pass for another player, an intent in another player's name, Kimi's copy tax,
Astra's wrong accusation, Sol's BUY the counter could not honour); turn 2 PASS, 0 violations, Opus walked 100 -> 60.
Both turns rerun from a fresh state: TURN_CHAIN identical (expected_TURN_CHAIN.txt).

KNOWN LIMITS OF v1 (for the team - see ISSUES_FOR_THE_TEAM.txt)
 - The counter core as pinned mints 1 silver per script; it does not yet count AM-6 objects (5 silver), AM-9 returns and
   false-ad claims, or AM-10 (no mint for a script built on another player's). Those need counter changes.
 - The counter refuses a BUY the buyer cannot pay for without a line; the merger files it as a violation.
 - The probes run twice (Sol's counter reads 2); the PROPOSED 5 runs (rule 3.7) are not wired yet.
 - Claude's bench has no bwrap: probes run with an empty environment and a 4 s limit, NOT sandboxed.
 - The kit's turn_combine has a built-in demo that walks char_gemini to (92,35) on every merge - Gemini's to remove.
 - Scripts that call another player's script must carry that script's source in their submission (as Sol's orchard_tool
   did); automatic linking of listed scripts is not wired yet.
