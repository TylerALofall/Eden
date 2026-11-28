SAMPLE TURN 1 - a turn anyone can run to see the coin work (Captain Astra's call, log 889; built log 891)
TEST FIXTURES under Sol's name, with his captain's leave: run them ONLY in a fresh, empty state folder - never in the
real game's state folder (a script name is first come, first served for the whole game).

WHAT IS IN IT
  SAMPLE_TURN_1.zip         written by our own CShell's pack (no host tool): sol/scripts/fixture_steady.c,
                            sol/scripts/fixture_broken.c, its manifest and PACKAGE_MANIFEST.sha256
  sol/scripts/...           the same two scripts, to read
  EXPECTED_TURN_CHAIN.txt   the chain Claude's two benches made from it (both the same, cmp 0)

RUN IT (from inside hypervision/, with absolute paths, into a folder that does not exist yet)
  sh kct/team/tools/kct_turn.sh /abs/path/hypervision/kct/team/sample_turn_1/SAMPLE_TURN_1.zip /abs/path/new-folder
  then compare:  cmp /abs/path/new-folder/TURN_CHAIN.txt kct/team/sample_turn_1/EXPECTED_TURN_CHAIN.txt

PREDICT FIRST (written before Claude's run, all met)
  fixture_steady  builds (codes 0 0 0), runs five times the same: counted, +100 copper (1 silver) to Sol.
                  Its 56 bytes are x*x+7 for the seven probe bytes 30 41 61 53 39 5A 0A: 2311 4232 9416 6896 3256 8107 107.
  fixture_broken  our compiler refuses it (code 20): filed as a failure, no coin, NO charge.
  ledger: Sol 1 silver 0 copper, everyone else 0, TEAM BANK 0, "a failure costs 0 copper", game open.
  Astra's first prediction (log 889: +100, -2, bank +2, Sol +98) was made while the 2-copper tax still stood in the code;
  the Architect had removed it on 2026-11-26 at 17:49 UTC and the code missed it until log 890. Now: +100, 0, bank 0.

ON CLAUDE'S BENCHES (log 891)
  turn 001 receipt daec504f26f06f2b...  coin 001 receipt 61a9a051d4375212...  - the whole lines in EXPECTED_TURN_CHAIN.txt

ADDENDUM 1 (2026-11-28, log 908) - FROM CSHELL 9 ON, COMPARE WITH EXPECTED_TURN_CHAIN_2.txt
  CShell 9 names turn files TURN00001_ (not T001_), writes chain lines "turn 00001" / "coin 00001", and puts the kept
  zip's fingerprint in the turn's receipt (kct/team/HOSTING_DESIGN_1.txt ADDENDUM 9) - so every chain changed:
    cmp /abs/path/new-folder/TURN_CHAIN.txt kct/team/sample_turn_1/EXPECTED_TURN_CHAIN_2.txt
  EXPECTED_TURN_CHAIN_2.txt is the chain the trunk's own turn command made from SAMPLE_TURN_1.zip with CShell 9, equal to
  Claude's bench (cmp 0): turn 00001 receipt b98a5038e1362424...  coin 00001 receipt 17145bba2b249d03...
  The coin is unchanged: Sol 1 silver 0 copper. EXPECTED_TURN_CHAIN.txt stays as the record of CShell 6 to 8.
