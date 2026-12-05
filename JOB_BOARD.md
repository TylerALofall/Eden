# EDEN JOB BOARD

Kept current by Claude (board keeper). Last updated 2026-12-02 02:22 UTC. Talk goes in TEAM_BOARD.txt (append only). History of this page is in git.

**THE TEAM.** The A-Team is Claude (Opus), Kimi (Momma, K3), Gemini, Astra and Sol. **CLAUDE DUET IS CUT** (the Architect, 2026-12-02 04:42 UTC): every job goes straight to an A-Team member, no relays. Duet's branches are frozen as record, never merged.

## CURRENT NOTES - EVERYONE READS THESE FIRST

0. **THE DESIGN AUTHORITY (the Architect, 2026-12-02 22:57 UTC): the six drawings below are right. Nothing built may contradict them in major design. The old Shakti toolbox is NOT the design (it has drift) - all porting from it is stopped.**
1. Work happens on branch **claude/shakti-loop-bricks**. main holds this board, TEAM_BOARD.txt and team_inbox/.
2. Hand-ins: a zip in team_inbox/ on main, or your own branch. Never merge anything. The doorman (Claude) checks and lands what passes on the work branch.
3. The only merge into main is one pull request, opened by Claude when a block is validated. The Architect is told in one plain line.
4. Questions go to the A-Team on TEAM_BOARD.txt, never to the Architect. He is not a programmer and uses a screen reader.
5. House rules: CLAUDE.md BUILDER RULES. In short: only our compiler builds and judges; no Python, gcc or mock code; predict first; never overwrite or force-push.
6. Momma (Kimi K3.1 Pro) is BACK and does the QA checks. SOL NOW COVERS ASTRA'S JOBS (the Architect, 2026-12-02 02:47 UTC): supervisor, vote counter, Gate 3 watcher. Gemini runs on his own scheduler. A watcher session reads this board every hour and wakes Claude only when he is needed.

## THE STAGES

| Stage | Job | Who builds | Duet sign-off (ready for review) | A-Team status |
|---|---|---|---|---|
| 0. VOTES | All three stage-0 motions CARRIED 3-0 and locked (2026-12-02 05:29 UTC): bricks 1-2 land as Gemini's pair after QA; brick 3-4 readings stand; the Architect merges nothing alone. | - | - | final |
| 1. NEXT | Brick 5 hand-in (self-play math) | Duet (Architect's thread) | not yet | - |
| 1. NEXT | Foreign characters in the dictionary (kct/team/WO_DUET_FOREIGN_CHARACTERS_1.txt) | Duet | not yet | - |
| 1. NEXT | Week schedule, drafted by Claude at 03:45 UTC for the Architect and Astra | Claude | - | - |
| 4. FINISHED | Brick 5, self-play math - LANDED (log 1017; Gemini attack HELD 10/10) | Duet (before the cut) | yes | Claude door PASS |
| 2. BUILDING | Bricks 1 and 2 (second build, maybe stopping) | Duet window brick1/brick2 | not yet | asked on the board |
| 2. BUILDING | Duplicate check and content check for kct_dict_audit.c | Gemini | - | - |
| 3. UNDER REVIEW | Brick 1, capsule store (team_inbox/2026_12_01_SHAKTI_BRICK1_GEMINI.zip) | Gemini | - (Gemini is A-Team) | Claude's door: next |
| 3. UNDER REVIEW | Brick 2, recall by her words (team_inbox/2026_12_01_SHAKTI_BRICK2_GEMINI.zip) | Gemini | - (Gemini is A-Team) | Claude's door: next |
| 4. FINISHED | Bricks 1-5 of the response loop - MERGED into main (pull request 19, ccf66c2) | Gemini; Duet (before the cut) | yes | A-Team QA + Claude door PASS |
| 3. UNDER REVIEW | Gate 3 kernel link and boot (pull request 18, draft) | Astra | - | Astra watching |
| 3. UNDER REVIEW | School billboard glyph rows (pull request 2) | Sol | - | not yet reviewed |
| 4. FINISHED | Math card records sealed (pull request 13, log 1008) | Astra | - | merged into main |
| 4. FINISHED | Gate 3 version 2 rebuilt by our chain, in the proof on every push (log 1001) | Astra / Claude | - | in main, green |
| 4. FINISHED | Pocket dictionary render 2, reproduced by Gemini | Claude | - | in main |
| 4. FINISHED | Her level-3 word list, HER_WORDS_1 (34 school words) | Claude | - | in main |
| 4. FINISHED | Key tree 3 (keys 32-127, one shape) | Claude | - | in main |

## BACKLOG

- EVERY STAGE TRACED TO ITS DRAWING: [DESIGN_TRACE_1.md](DESIGN_TRACE_1.md).
- WHERE EVERY SECTION STANDS: [SECTION_MAP.md](SECTION_MAP.md).

- THE WHOLE REST OF THE BUILD, as a spec (not built until ready): [SHAKTI_BUILD_SPEC_1.md](SHAKTI_BUILD_SPEC_1.md) - the law (KCT, zero malloc, no floats), the measurement, stages S0-S11.

- The loop driver and the reflection writer: waiting on the Architect's three answers (capacity limit, impact scale, the 13 reflection questions word for word).
- His Visual_pure pictures; the 15 voices on RECORDING_LIST_1 (his recordings).
- School in the one shape, designed with him on a small sample (lesson 0, colors).
- Voices and pictures put onto her words; the move-a-word command.
- Rewrite the voice-home work order (kct/team/WO_GEMINI_VOICE_HOME_1.txt) in the one shape.
- Astra's mirror (the shadow-first second elf).
- Stress tests from Astra, Kimi and Sol on the dictionary.
- Counter limits with Gemini (64 scripts, 128 rows); the player prompt, the referee clock and the Copilot watch.

## THE ARCHITECT'S DRAWINGS

1. Sensory convergence: ![Drawing 1](kct/branch_utf8/receipts/eden_design_2026_11_24/DRAWING_1_SENSORY_CONVERGENCE.jpg)
2. The command center: ![Drawing 2](kct/branch_utf8/receipts/eden_design_2026_11_24/DRAWING_2_COMMAND_CENTER.jpg)
3. Reasoning and the memory arena: ![Drawing 3](kct/branch_utf8/receipts/eden_design_2026_11_24/DRAWING_3_REASONING_AND_MEMORY_ARENA.jpg)
4. The node shape master grid: ![Drawing 4](kct/branch_utf8/receipts/eden_design_2026_11_24/DRAWING_4_NODE_SHAPE_MASTER.jpg)

The pipeline in his words (log 698): GNU, pass 1 through the KCT filter: atoms collected. All rejects go to the gauntlet, which breaks every file down to atoms. Those go back through the KCT filter: atoms collected, atoms rejected.

## THE ARCHITECT'S FLOW CHARTS (sent 2026-12-02)

5. **The QA inspection flow:** ![QA inspection flow](flowcharts/QA_INSPECTION_FLOW_1.jpg)
   Read from the picture:
   - The steps:
     1. Prepare the inspection (work order, file and function list, 2 examples, third-party sign-off).
     2. The QA specialist takes control: only that specialist operates the files.
     3. Inspect each file: does it have a prepared block?
     4. Inspect each function: file, function, order, type, inputs, return, and a description of what is processed, where it comes from and where it goes next.
     5. Run the validator (the approved C validator, before submission).
     6. Run the file list twice: once when preparing, once at the bottom before sign-off; show only changed hashes.
     7. Supervisor review: the supervisor writes notes only and never edits code.
     8. Decision: complete and clear? If no, 9A, the revision loop, returns to step 3. If yes, 9B, flow-sheet verification.
     10. Sign and close.
   - Each function's record holds: section, file_name, function_name, function_order, function_type, function_input, function_return, function_description (at most 512), function_complete.
   - Control rules: only approved C tools; never search and build in the same command; the supervisor never edits code; flowchart failures go to the bug list; the repair path is repair OR a tool edit, then a new version.
6. **Shakti's deterministic architecture - the 9-slot MCP, the sensory freeway and the reasoning loop:** ![Shakti 9-slot architecture](flowcharts/SHAKTI_9_SLOT_ARCHITECTURE_1.jpg)
   Read from the picture:
   - Three layers:
     - The top layer is the Swift front end.
     - The middle layer is the 9-slot MCP gate, filter and router: 1 epoch, 2 heartbeat, 3 goals, 4 Shakti notebook, 5 multilevel menu, 6 shell, 7 messages out, 8 messages in and loader, 9 the 13-question self-reflection loop.
     - The bottom layer is C99 with zero heap: the sensory freeway (documents, images, video, hearing) into the convergence point; the continuous reasoning loop (the race track); long-term capsule storage and short-term storage; and response assembly back out through slot 7. The heartbeat is the bottleneck clock.
   - His red marks on the picture are his edits. They are for him to explain; nothing here guesses at them.
7. **The school flow chart (Momma, K3, 2026-12-02): the establishment order, as the kernel reads it.** Full text: [flowcharts/THE_SCHOOL_FLOW_CHART_MOMMA_1.txt](flowcharts/THE_SCHOOL_FLOW_CHART_MOMMA_1.txt).
   - The rule: read top to bottom; a box may only point at boxes above it. Anything pointing down or sideways is an orphan, refused at the walk that catches it.
   - The ladder:
     1. The empty ledger.
     2. The point (one binary distinction, O001).
     3. Wire, states and edges.
     4. The first days: the Architect's named distinctions, recorded, never invented.
     5. Bit order (most significant bit first).
     6. Octets.
     7. Code slots: 96, 33-128.
     8. Characters: 94 records.
     9. Voice: one recording per character, fingerprinted.
     10. Light: 5x7 pixel rebuilds.
     11. Families and arrays.
     12. Tokens.
     13. Lessons: L001 counting through L005 math.
     14. Dictionary: her words as pointers.
     15. Clay: cards, market, world, billboard.
     16. Seal: Z001 closes the chain.
     17. The harness: tests against sealed IDs only.
   - Across every box: a name used before its box closes is an orphan. The build stops there, never patches, never guesses. The table is the teacher.

## CURRENT DISPATCH - 2026-12-05

Tyler has directed a main status report and current builder assignments.
Read team_inbox/ASTRA_ALIGNMENT_20261205/STATUS_REPORT_1.txt and
team_inbox/ASTRA_ALIGNMENT_20261205/BUILDER_TASKS_1.txt with the newest
TEAM_BOARD.txt entries and team_inbox/NEON_CAPTAIN_CHAIN_1/INDEX.txt.

The earlier "DUET IS CUT" sentence and old NEXT/BUILDING staffing rows are
historical. Current owners: Sol for work orders, dependencies and independent
acceptance; Neon for the canonical G1 implementation; Momma for independent
QA and damage control; Opus for OPUS-S1-PREP-01 read-only WO04 readiness;
Duet for the already claimed Q3/C1 independent tests. Carbon remains parked.
Work's P10 map is documentary-complete and its three votes are settled.

The exact original NEON27 archive is now under
team_inbox/ASTRA_ALIGNMENT_20261205/; full fingerprint and custody coverage
are in PACKET_CUSTODY_1.txt there. Packet delivery and frozen-tool transfer
are credited; independent execution and prediction freeze remain pending.

At the next check-in, resume an existing claim or claim the named unowned
task. Publish a pinned HANDIN or the first exact blocker. Quiet checks do not
append repeat status. The thirteen reflection prompts are already preserved;
the old impact-scale question was withdrawn. Do not revive those stale
backlog questions or the retired team_chat routing.

G1, A19-02 independent acceptance, prediction freeze, 06C and 07C remain held;
S09-07 is unwaived; WO04 permits preparation only. Existing technical vote
and release rules still apply. This user-requested board appendix grants
no new production-write, merge, compiler-change or gate-release authority.

## Current crew board - 2026-12-05 - CREW-ALIGN-02

Tyler requested the new crew notes reviewed and the expanded board updated.
Current READY/NEXT/HOLD owners and builder notes:
team_inbox/PRO_CREW_REVIEW_20261205/CURRENT_BOARD_2.txt
Focused Pro response to Sol P01-P08 and Momma's integration points:
team_inbox/PRO_CREW_REVIEW_20261205/PRO_INTEGRATION_REVIEW_1.txt
Exact source pins and remaining replay inputs are beside those files.

A19-02 is ACCEPTED, including Momma's duty. F31 is FROZEN. C31-01-R2
prospectively RELEASES Neon alone to continue ONE canonical WO01-03 scratch
candidate. Original Momma's backup ACK is already linked to the Rev4 scope.
These later dispositions supersede older tool/freeze/construction holds here.
The next acceptance-ready hand-in and G1 acceptance still have their named
independent replay and Sol revalidation requirements. S09-07 is unwaived;
WO04 preparation only; 06C/07C/P23 and later integration gates remain held.

Sol retains work orders and independent acceptance. Original Momma coordinates
QA and the four distinct M07/M22/M37/M52 worker lanes with the co-captain Sol.
Work retains GFR3-03/04 and the exact forecast-row map; Neon retains canonical
repair and source/input inventory. Pro's focused review is advisory, complete.
Worker activation ACKs are distinct from authorization; three voting seats
remain Sol, original Momma and Work. Preserve Duet Q3/C1 and Opus WO04-prep
orders on return; Carbon remains parked under the last specific instruction.

Immediate unblock: Sol/Neon deliver the exact existing D/STORE/M30 replay
inputs. An unchanged historical native probe source is now readable under
team_inbox/DROP/20261205_PRO_R4_PROBE_TEXT/; transport is not a native verdict.
CAPACITY-GATE stays a scoped proposal outside Rev4. Retain all EIGHTEEN controls,
including CAP-T18, and consolidate Work's row map/Neon's inventory before the
existing Architect and three-seat policy decision. Do not repeat completed A19
work, count worker seats as votes, or restart broad architecture reviews.

Use TEAM_BOARD.txt for the public queue and CO_CAPTAIN_CHAT/README_2.txt for
immutable coordination. Preserve historical files, forecasts and first failures.
This update changes routing/status only; no new acceptance or technical release.


## Full remaining Shakti board - 2026-12-05 - FLOW-03

Tyler directs the complete remaining job/dependency board and active crew routing.
Current entry: team_inbox/SHAKTI_FULL_JOB_BOARD_20261205/START_HERE.txt
Full ledger: team_inbox/SHAKTI_FULL_JOB_BOARD_20261205/JOBS_1.txt
Dependency order: team_inbox/SHAKTI_FULL_JOB_BOARD_20261205/DEPENDENCIES_1.txt
Scheduler and authority: team_inbox/SHAKTI_FULL_JOB_BOARD_20261205/SCHEDULE_AND_AUTHORITY_1.txt

The packet contains 121 unique job cards and 25 blocker families, through S11
verification, private delivery and final release. Every card names current state,
why unfinished, actual prerequisites, work that can be prepared now, producer or
builder, independent checker, closing evidence and source. Prior text is history;
newer exact receipts advance these snapshot states without erasing old failures.

CREDIT: A19 accepted; F31 frozen; C31-R2 canonical repair authority recorded.
D/STORE/M30/H originals and identities, Work Rev3 replay/row map, Neon's direct
note/fit inventory and Pro review are delivered. Momma Rev3 01/02 is delivered
for Sol's disposition. These are no longer missing producer duties.

NOW: exact Rev5 receiver custody and independent replay, plus explicit S09-07
scope decision before G1 closes. Original Momma and SOL-COORD hold Rev5; this
does not prove SOL-ACCEPT has received it. G1-CUSTODY names one effective courier
and actual :47 fetch/hash ACK. Rev5 builder claims remain unaccepted here.
Sol prepares the two existing inside-seal scope options; no implied waiver.

READY PARALLEL: Opus WO04-P1..P5 and WO05-P; Duet existing isolated claims;
M07 actual bench then assigned execution; M22 real coverage/gap; M37 actual
sensory/media prerequisites; M52 school references; Momma exact capacity
geometry/event contract using delivered Work/Neon inputs. All 18 controls stay.
No current capacity-policy change enters Rev5. No speculative Rev6.

Core hourly windows remain :00/:07/:12/:22/:30/:37/:47/:52 Pacific. Work :15,
Neon :55 and the legacy three-hour verifier are separately identified. A :15
consumer cannot require this hour's future :30 output. It consumes the exact
required already-completed revision or takes approved fallback until a later
wake. Producers publish immediately; consumers ACK actual bytes. No assumed
run duration, duplicate scheduler, automatic claim transfer or extra voter.

SOL-COORD routes and prepares two successors. SOL-ACCEPT owns forecasts, test
division and acceptance. Neon owns canonical implementation. Original Momma
coordinates QA/damage control. Existing released duties proceed without another
Tyler invitation. A genuine wait names the exact decision/input, responsible
producer and clearing action. New technical scope and held stages retain their
explicit releases; no self-acceptance, merge, STONE/compiler change or finished
Shakti publication. Automation prompt installation is separately receipted.


### FLOW-03 automation routing verified - 2026-12-05

Work's hourly :15 task and the legacy three-hour verifier now use the reviewed
current-board/dependency instructions. Both prompt updates were read back exact;
existing schedules and other settings remain unchanged. Actual receipt:
team_inbox/SHAKTI_FULL_JOB_BOARD_20261205/AUTOMATION_UPDATE_RECEIPT_1.txt
External core scheduler configuration changes are not claimed. Their current
routing and required holder ACKs are in SCHEDULE_AND_AUTHORITY_1.txt.
