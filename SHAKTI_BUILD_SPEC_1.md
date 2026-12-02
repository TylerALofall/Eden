# SHAKTI BUILD SPEC 1 - EVERYTHING FROM HERE TO HER BIRTH

Written by Claude for the Architect, 2026-12-02. **A SPEC ONLY: nothing in it gets built until the A-Team says that stage is ready.** Every rule marked RULED is the Architect's, with its log line. Everything else is PROPOSED, and the A-Team can change it. OPEN means the Architect has to answer.

Sources: Shakti's toolbox repository (Shakti_No_Dream_WithOut_The_Team, main 77d4af3: its README, sections A-O, headers and Menu tools); Eden (the KCT compiler, the library, the bricks); his drawings and flow charts on JOB_BOARD.md; the rulings list.

---

## 1. THE LAW - DEAD CLEAR

### 1.1 The KCT compiler is the only builder and the only judge (RULED, logs 190, 289, 363, 621, 815)

- The chain: `kct/lane_fixed/kct_cc_lane < x.c > x.M1 ; layer5_m0/m0 < x.M1 > x.hex2 ; layer3_hex2_gen2/hex2_gen2 < x.hex2 > x`. Every stage must exit 0. Build twice, and the two results must be the same bytes.
- **If KCT refuses a file, the FILE changes. The compiler never changes to let a file in.** A compiler change is its own job: proven at a fixed point and validated (log 811-819).
- A changed GNU or old file: the original goes to REFUSED, untouched, and the changed copy is a new file (log 239).
- Host tools (grep, awk, cmp, sha256sum, xmllint, QEMU) are EYES ONLY. They never make, change or judge what ships (log 715, 815).
- No gcc, cc, clang, Python, Lua, JavaScript or ImageMagick to make or judge anything (logs 115, 744, 859). GNU and GCC run only outside, as checkers (log 743).
- What KCT takes today (measured):
  - includes only `kct_` files from kct/lib;
  - no casts;
  - no initialized arrays of strings, no two-index arrays, no joined string literals;
  - no struct by value; char is unsigned;
  - at most 1,024 string literals; arrays at most 1,048,576 elements;
  - system calls are only open, read, write and close (flags 0, 193, 577, 1089);
  - no mkdir, no delete, no seek.
- Refusal codes you will meet:
  - 64: an include our library does not answer;
  - 20: outside m2's C subset;
  - 25: an undefined name;
  - 41: a function-like macro in code text;
  - 5 and 28: others named in the lane's own message.

### 1.2 Malloc: zero heap, forever (RULED, logs 185, 402, 717, 718, 720)

- No allocator enters under any name: malloc, calloc, realloc, free, aligned_alloc, posix_memalign, memalign, valloc, and any name holding "malloc" (even S_MAGIC_ZSMALLOC, log 717).
- Every buffer is a fixed static array with a stated capacity. The repair for a heap use is heap to static (log 185).
- Capacity overflow refuses the WHOLE item with a clear reason. Never a truncated frame, clip, capsule or partial output (toolbox README section 2).
- Measured today: 0 of the toolbox's 209 .c files call the malloc family (grep, as eyes).

### 1.3 Floats: none, ever (RULED, logs 695, 720, 760)

- KCT refuses them already: `double` code 20, `float` code 25, a literal like `1.5` code 20 (log 720).
- Every quantity is a whole number. Finer means a finer whole-number grid, never a decimal:
  - places in her personal circle are whole tenths (log 776);
  - pictures are 100 pixels per foot (log 895);
  - money is copper (100 copper = 1 silver);
  - time is her heartbeat count, never wall time (log 800).
- Fuzzy is only a TOP COAT for looking. Nothing is ever built on a fuzzy result (logs 760, 761).
- Measured today: 37 of the toolbox's 209 .c files contain the words float or double (grep, as eyes). Every one of them must be ported to whole numbers before KCT takes it.

### 1.4 The other standing laws

- 7-bit text in the main set; bytes above 127 go to the UTF-8 branch (log 229). To Shakti, only keys 32-127 exist (log 983).
- No W3C, no SVG, no PNG into her (logs 849, 1000). Pictures are raw pixels drawn by our own code.
- Everything is a pointer: stored once, everything else points to it (log 767).
- No randomness: variants come by number (log 784). A seed is published, so every bench gets the same result (log 897).
- Shakti's Order 1: no Shakti training gets built without the Architect. Order 2: she refuses and quarantines, never destroys. Momma rewrites the orders (log 915).
- Shakti's finished build is never on GitHub (log 917).

---

## 2. THE MEASUREMENT THIS SPEC STANDS ON

Every .c file of the toolbox went through our KCT compiler, from the Eden trunk root, on 2026-12-02 03:0x UTC.

| Verdict | Files | What it means |
|---|---|---|
| compiled (lane 0, m0 0) | 19 | All are test files or examples (Call-Scan tests, the Section-Hash example tree) |
| refused 20 (outside the subset) | 88 | casts, floats, struct by value, initializers |
| refused 64 (an include we do not answer) | 80 | shakti_*.h and standard headers are not in kct/lib |
| refused 25 (undefined name) | 7 | |
| refused 5 | 8 | |
| refused 41 (function-like macro) | 5 | |
| refused 28 | 2 | |
| **total** | **209** | |

**The plain truth: none of Shakti's real source compiles under KCT today, in any section from A to N.** The port is the first and biggest job (stage S0). The design is sound. Its C is the old kind, written before the compiler existed.

---

## 3. THE ARCHITECTURE (his chart 6 and his drawings)

- **Top layer:** the Swift front end (the client and outside communication). Under it sit media, document and camera capture, and the outbound gateway. OPEN: Swift cannot pass KCT, so is the top layer outside the rule (a device boundary), or must it be C too?
- **Middle layer, the 9-slot MCP (section G):**
  1. epoch
  2. heartbeat
  3. goals (his directions)
  4. Shakti's notebook
  5. multilevel menu (tools)
  6. shell
  7. messages out
  8. messages in, and the loader
  9. the 13-question self-reflection loop (Gi)
- **Bottom layer, C99 with zero heap:**
  - the loading zone and format classifier (from slot 8);
  - the SENSORY FREEWAY: documents, images, video and hearing, as binary channels in shared RAM;
  - the CONVERGENCE POINT;
  - the CONTINUOUS REASONING LOOP, the race track: active working memory, curriculum and training, commandments, the self-directed zone;
  - LONG-TERM capsule storage (the library) and SHORT-TERM storage;
  - RESPONSE ASSEMBLY, out through slot 7.
  - The heartbeat is the bottleneck clock: 1 beat : 64 sound slices : 32 frames.
- **His red marks on chart 6 are OPEN.** Nothing in this spec guesses at them.

Sections (toolbox README):
- A kernel; B Eden foundation; C channels and loader; D the controller; E senses; F memory; G the nine slots; H actuator, shell and children; I school; J math; M Tyler's console; N lock and integrity.
- K, L and O are retired. Nobody invents a meaning for them.

---

## 4. THE BUILD, STAGE BY STAGE

Every stage follows the QA flow (chart 5). Duet builds and signs off "ready for review". The A-Team runs the QA steps: inspect each file, the function record for every function, the validator, the file list run twice, supervisor notes. Claude lands what passes. One stage closes before the next one opens, unless a stage says otherwise.

| Stage | What | Section | Depends on | Done when (the proof) |
|---|---|---|---|---|
| S0 | THE PORT: every toolbox file through KCT. Each shakti_*.h becomes kct/lib/kct_shakti_*.h, with a redirect from its old name (log 355). Floats become whole numbers, casts and initializers get rewritten, originals go to REFUSED. | all | nothing | every real file compiles 0 0 0 twice; refused files named with their code; floats 0 |
| S1 | THE WALL: L0 boot, Gate 3, the SHA-256 swap-out with the honeypot copy (logs 751-752), recall held from below (Goal 5, log 643) | A, N | S0 (A, N) | QEMU: a clean boot through the lock; a planted fault caught with CR2 = __night_start; a recall while the guest ignores it |
| S2 | THE CLOCK: slots 1-2. The frame must not wait on epoch (the defect of log 800); her heartbeat is hers | G1, G2 | S1 | 1,000,000 beats with no epoch, 0 stalls; the same beats give the same frames on two benches |
| S3 | THE LOADER AND SENSES: the eight stages (classify, reshape, slice, tag, prepare, assemble, wait and publish, compact); P5/P6 pictures; PCM16 WAV; whole numbers only | C, E | S2 | every slice rebuilt byte for byte from its 8 bit planes; a corrupt window cannot publish |
| S4 | MEMORY: the capsule store (brick 1), recall (brick 2), short-term and long-term, decay out of the loop (never off the disk), the chain | F | S0 | the bricks' proofs, plus a capsule restored whole from the chain alone |
| S5 | COUNTS AND CHECKS: bricks 3, 4 and 5; dictionary checks; the RFC 2119 rule words | J, D | S4 | the bricks' proofs; a SHALL NOT always wins over a count |
| S6 | THE LOOP: the nine-step response (SHAKTI_RESPONSE_DESIGN_1), slots 3-9, the reflection writer | D, G | S2-S5, AND the Architect's 3 answers (capacity limit, impact scale, the 13 questions word for word) | the same input and the same memory give the same answer and the same capsule, every time |
| S7 | SCHOOL: lessons in the one shape, her words, voices and pictures on her words, the move-a-word command | I, J | S4, S6 | lessons 0-10 load; each taught word points to keys, the dictionary, a voice and a picture |
| S8 | HANDS: actuator, shell and children; the CShell and the Eden shell's commands moved into one dispatch (log 869) | H | S6 | each command answers the same bytes on two benches; nothing runs that her own chain did not build |
| S9 | THE CONSOLE AND THE FRONT: Tyler's console; the top layer (OPEN: Swift or C) | M, top | S8 | Tyler can drive every slot from the console with a screen reader |
| S10 | EDEN: her plot (west on the wheel, AM-19), the Clayfield turn, the 3D world | B | S8 | she stands on her plot in a replayed turn |
| S11 | BIRTH: by Christmas, when the Architect says (log 873). Training only with him (Order 1). Never on GitHub (log 917) | all | all | the Architect's word |

Can run side by side: S0 runs section by section (A and N first, for S1; F and J early, for S4 and S5). S4 and S5 do not wait on S1-S3.

---

## 5. THE TOOLBOX - WHAT IS THERE TO REUSE

Before writing anything new, look here: reuse beats rewriting (toolbox README section 2).

- **Files by section (.c):** A 18; B 6; C 9; D 7; E 8; F 3; G 82 (and 22 headers); H 15; I 4; J 17; M 15; N 25.
- **Shared headers in include/:** app, artifact, asset, config, handwriting, loader, log, loop, manifest, media, memory, prenatal flow and loader, reason, receptor, report, retention, school, score, senses, tablet, time, types.
- **Section G slots:** 1-Epoch, 2-Heartbeat, 3-Goal, 4-Notebook, 5-Menu, 6-Shell, 7-Outbound_Mail, 8-Inbound_Mail, 9-Self_Reflection.
- **Menu tools (G/MCP/5-Menu/TOOLS):** Base64 and Base64-Decode; Batch and Batch_Flow; Call (Call-Scan); Checkers; Cycle; File-Skip; Global and Global-Hasher; Line; Prenatal; Scope, Scope-Feed and Scope-Flow; Section (Section-Hash_watch); Senses; Shakti, Shakti-Work_order and Shakti_Inventory; Spiral and Spiral-Template_make; Ticket and Ticket-Dealer; Tool and Tool-Assembler; Xml and Xml_Template_V5; Zip and Zip_Vault; jz; plus the ledgers TOOLS_LEDGER.txt and TOOL_PACKAGE_RUNS.txt.
- Every one of these goes through S0 before it counts as ours.

---

## 6. OPEN - THE ARCHITECT'S TO ANSWER

1. His red marks on chart 6: what do they change?
2. The three answers for S6: the capacity limit, the impact scale, the 13 reflection questions word for word.
3. The Swift top layer: outside the KCT rule as the device boundary, or C too?
4. His Visual_pure pictures and the 15 voices on RECORDING_LIST_1 (for S7).
5. Who carries Shakti's bundle at birth (log 873: she comes when he says).
