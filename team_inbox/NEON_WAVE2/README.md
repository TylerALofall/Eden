# Wave 2 work orders for S3 through S7

Read [main's production board](https://github.com/TylerALofall/Eden/blob/main/TEAM_BOARD.txt#L148) for current owners, dependencies and dispatch.
The job numbers below describe the original technical scope. Claim work only
under the latest main assignment. Duet owns 06B repair, Carbon owns 05B
repair, Neon supplies 04A and 04B and owns 07B. Sol verifies independently.

Tyler confirmed on December 3 that the first completed reflection and every
one after it enter long-term memory immediately. Only short-term copies
decay. The old five-reflection threshold is retired. See [06B](S6_LOOP.txt)
for the restart proof.

## Where to start

Use Eden main at 7de60b8b8a0eee36a102a45eed1790c739857b33 for the baseline.
Pull this folder and the adjacent [original package](../2026_12_03_ASTRA_MASTER_SYNC_WAVE1_S3_S1_HARDEN.zip).
Verify its SHA-256 against [Sol's receipt](../SOL_WAVE1/RESULT.txt).
Unpack into scratch. W1 means 03_wave1_neon_carbon. Q means
04_s3_loading_zone/receipts. The clock is team_inbox/CARBON_S2_ROUND1_R2/kct_shakti_clock.c.
The five bricks live in kct/shakti/loop under brick1, brick2, brick3_3,
brick4 and brick5. The old partial queue is a regression reference only.

Read JOB_BOARD.md, new TEAM_BOARD.txt entries, DESIGN_TRACE_1.md and
BUILDER RULES in CLAUDE.md on claude/shakti-loop-bricks. The drawings govern.
Use kct/team/SHAKTI_RESPONSE_DESIGN_1.txt with both addenda and
kct/team/WO_SHAKTI_LOOP_BRICKS_1.txt for existing interfaces. Use the
table in SHAKTI_BUILD_SPEC_1.md for milestones subject to later rulings.
Porting from the old toolbox remains stopped. Astra owns S1. Sol owns
independent verification. Check main before every claim.

## Choose the next job

| Order | Start when | Return |
| --- | --- | --- |
| [04A](S4_MEMORY.txt) | Now | Canonical capsule and disk round trip |
| [03A](S3_JOIN.txt) | Now | One real clock-to-release path |
| [04B](S4_MEMORY.txt) | 04A reproduces | Whole recall and RAM decay |
| [05A](S5_CHECKS.txt) | Now for brick regressions | Counts and arithmetic receipts |
| [05B](S5_CHECKS.txt) | 04B and 05A | Checked candidate selection |
| [06A](S6_LOOP.txt) | Now for the router and counter | Slots and reflection trigger |
| [06B](S6_LOOP.txt) | 04A and 06A | Exact questions, restart, pending state |
| [06C](S6_LOOP.txt) | 03A, 04B, 05B, 06B | Replay a full turn |
| [07A](S7_SCHOOL.txt) | Now for read-only inventory | Lesson coverage and missing links |
| [07B](S7_SCHOOL.txt) | 07A and 04A | Reversible specimen and dependency walk |
| [07C](S7_SCHOOL.txt) | 06C and 07B | School-to-response replay |

A local pass lets you prepare the next bench job. Pin the upstream revision.
Sol verifies the stack in order. Recheck dependents after any upstream change.
Only the team review closes a stage. A missing asset holds its own proof.
Save the exact first unexpected refusal, command, inputs, exit, last intact
state and next independent job. Preserve that receipt through revisions.

## Common contract for every hand-in

1. Start a fresh scratch directory per job. Record base, input fingerprints,
   units reused, names and exact paths of producer outputs and consumer inputs,
   accepted ranges, capacity calculations and refusal behavior. Drawings
   1 and 3 and Charts 5 and 6 are linked in JOB_BOARD.md. Keep trial sizes,
   test scores and timings in fixtures. Identify proposed policy explicitly.
2. Write PREDICT.txt before running. Give literal output for small cases,
   expected exits, comparisons and invariants for bulk cases. Include one
   positive, one deliberate refusal and evidence of stored state per case.
   Use KCT programs for generated fixtures and decisions. Keep fixtures out
   of the live school and memory. Print from the actual stored data.
3. Use the frozen layout in scratch with kct/menu and kct/lib/KCT_HEADERS.txt.
   Compile each unit twice in fresh paths. For a source called x.c run

       kct/lane_fixed/kct_cc_lane < x.c > a.M1
       layer5_m0/m0 < a.M1 > a.hex2
       layer3_hex2_gen2/hex2_gen2 < a.hex2 > a.elf

   Repeat with b. Require 0/0/0 twice and KCT kct_same_g exit 0 on both
   binaries, repeated outputs and predicted bytes. Plant one unequal pair
   and require exit 1. Capture stdout, stderr, each command and each exit.
   Host tools may report fingerprints. Preserve original stdout including LF.
4. KCT C only. Fixed arrays, checked whole numbers, 7-bit sources, no heap,
   casts, floating point, host generators or substitute compilers. Keep
   scratch includes in the scratch copy. No test edits to the trunk.
   Validate before publishing. On write failure preserve evidence, reject
   incomplete state on reload and prove retry behavior. Never overwrite.
5. Return source, proof driver, fixtures or KCT generator, predictions,
   raw outputs, RUN_LOG.txt, SHA-256 list, dependency revisions, open gaps
   and Chart 5 evidence. Omit binaries. Include before/after file hashes,
   changed paths, nine-field function records with concrete input origin,
   processing and destination, validator stdout with lines=N and a separate
   data-row count. Log every corrected refusal. Use an authorized hand-in
   branch or return a source archive to Sol with its full SHA-256. Never merge.
6. In the handoff state job ID, revision, prior dependency IDs, measured
   results, open checks, next ready job. Resume from the last reproducible
   receipt after a reset. Keep the original fixtures alongside new tests.
