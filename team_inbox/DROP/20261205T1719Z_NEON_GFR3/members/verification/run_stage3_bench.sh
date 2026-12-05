#!/bin/bash
set -u
RDIR="$1"
TAG="$2"
BDIR="/working_dir/c_5fb34baec2fda5a5/tmp/stage3_g1_build/build"
FX="/working_dir/c_5fb34baec2fda5a5/tmp/g1_team_sol19/stage2_fixtures"
CAP="/working_dir/c_5fb34baec2fda5a5/tmp/g1_coupled_r4/build_a/kct_capsule"
SAME="/working_dir/c_5fb34baec2fda5a5/tmp/g1_coupled_r4/build_a/kct_same_g"

M1="$BDIR/kct_06b_l3_intake.$TAG"
M2="$BDIR/kct_06b_l3_bundle.$TAG"
M3="$BDIR/kct_06b_l3_pool.$TAG"
M4="$BDIR/kct_06b_l3_commit.$TAG"

rm -rf "$RDIR"
mkdir -p "$RDIR/slot9" "$RDIR/slot9_b17" "$RDIR/s_p18_1" "$RDIR/s_p18_2" "$RDIR/s_p18_3" \
         "$RDIR/store_e2e" "$RDIR/store_2row" "$RDIR/store_473" "$RDIR/store_orphan" "$RDIR/store_tamper" \
         "$RDIR/store_gf03b" "$RDIR/store_17" \
         "$RDIR/pool" "$RDIR/pool_leg" "$RDIR/pool_gf03" "$RDIR/pool_mem" "$RDIR/pool_17"

cp -r "$FX/store_2row/"* "$RDIR/store_2row/"
cp -r "$FX/store_473/"* "$RDIR/store_473/"
cp -r "$FX/store_2row/"* "$RDIR/store_orphan/"
cp "$RDIR/store_orphan/capsule_00000002.cml.xml" "$RDIR/store_orphan/capsule_00000003.cml.xml"
cp -r "$FX/store_2row/"* "$RDIR/store_tamper/"
printf "X" >> "$RDIR/store_tamper/capsule_00000002.cml.xml"

echo "=== M1: P01.1, P01.2, P03a.2, P05j ==="
"$M1" ingest_06a "$FX/calls_22.out" "$RDIR/slot9"; echo "P01.1_rc=$?"
"$M1" ingest_06a "$FX/calls_next8.out" "$RDIR/slot9"; echo "P01.2_rc=$?"
"$M1" ingest_06a "$FX/calls_22.out" "$RDIR/slot9"; echo "P03a.2_rc=$?"
"$M1" ingest_06a "$FX/ctx_16385_overcap.out" "$RDIR/slot9"; echo "P05j_rc=$?"

echo "=== M2: P04a, P04b, P05f.0/1v2/2v2/3v2, P06b.1 ==="
"$M2" seed_anchor_ver "$RDIR/slot9/anchor.cml.xml" 3 anchor_v3; echo "seed_rc=$?"
"$M2" prepare_bundle_pyr "$RDIR/slot9" "$RDIR/store_e2e" P1 100 "$FX/answers_v1.txt" "$RDIR/draft_P1.cml.xml" 1 0 pyr64k; echo "P04a1a_rc=$?"
"$M2" verify_bundle "$RDIR/draft_P1.cml.xml" "$FX/answers_v1.txt" P1 100; echo "P04a1b_rc=$?"
"$M2" verify_bundle "$FX/pre_seal_draft_P1.cml.xml" "$FX/answers_v1.txt" P1 100; echo "P04b1_rc=$?"
"$M2" prepare_bundle_pyr "$RDIR/slot9" "$RDIR/store_2row" P1 100 "$FX/answers_v1.txt" "$RDIR/draft_2row.cml.xml" 1 0 pyr64k; echo "P05f0_rc=$?"
"$M2" prepare_bundle_pyr "$RDIR/slot9" "$RDIR/store_473" P1 100 "$FX/answers_v1.txt" "$RDIR/draft_473.cml.xml" 1 0 pyr64k; echo "P05f1v2_rc=$?"
"$M2" prepare_bundle_pyr "$RDIR/slot9" "$RDIR/store_orphan" P1 100 "$FX/answers_v1.txt" "$RDIR/draft_orphan.cml.xml" 1 0 pyr64k; echo "P05f2v2_rc=$?"
"$M2" prepare_bundle_pyr "$RDIR/slot9" "$RDIR/store_tamper" P1 100 "$FX/answers_v1.txt" "$RDIR/draft_tamper.cml.xml" 1 0 pyr64k; echo "P05f3v2_rc=$?"
"$M2" recall_bundle_store "$RDIR/store_2row" 2 "$RDIR/recalled_2.cml.xml"; echo "P06b1_rc=$?"

echo "=== M2: P18a all 3 exact fixtures (no draft created) ==="
"$M1" ingest_06a "$FX/p18a1_calls_15500.out" "$RDIR/s_p18_1" >/dev/null
"$M2" prepare_bundle_pyr "$RDIR/s_p18_1" "$RDIR/store_e2e" P1 100 "$FX/answers_v1.txt" "$RDIR/dp18_1.cml.xml" 1 0 leg16k; echo "P18a1_rc=$?"
test ! -f "$RDIR/dp18_1.cml.xml"; echo "P18a1_no_draft=$?"
"$M1" ingest_06a "$FX/p18a2_calls_16000_q7000.out" "$RDIR/s_p18_2" >/dev/null
"$M2" prepare_bundle_pyr "$RDIR/s_p18_2" "$RDIR/store_e2e" P1 100 "$FX/answers_v1.txt" "$RDIR/dp18_2.cml.xml" 2 0 pyr64k; echo "P18a2_rc=$?"
test ! -f "$RDIR/dp18_2.cml.xml"; echo "P18a2_no_draft=$?"
"$M1" ingest_06a "$FX/p18a3_calls_8200.out" "$RDIR/s_p18_3" >/dev/null
"$M2" prepare_bundle_pyr "$RDIR/s_p18_3" "$RDIR/store_e2e" P1 100 "$FX/answers_v1.txt" "$RDIR/dp18_3.cml.xml" 3 0 pyr64k; echo "P18a3_rc=$?"
test ! -f "$RDIR/dp18_3.cml.xml"; echo "P18a3_no_draft=$?"

echo "=== GF01 + GF02 + GF03 ==="
"$M3" init_pool "$RDIR/pool" pyr64k; echo "init_pyr_rc=$?"
"$M3" load_protected_pyr "$RDIR/pool" 9 "$RDIR/slot9/anchor.cml.xml" 1 1 100 anchor_v3; echo "prot_res_deny_rc=$?"
"$M3" load_protected_pyr "$RDIR/pool" 9 "$RDIR/slot9/anchor.cml.xml" 1 0 100 anchor_v3; echo "prot_s9_rc=$?"
"$M3" load_protected_pyr "$RDIR/pool" 8 "$FX/a1.cml.xml" 2 0 100 prot_t2; echo "prot_s8_rc=$?"
"$M3" coupled_admit_pyr "$RDIR/pool" 15 "$RDIR/draft_P1.cml.xml" 1 0 100 P1; echo "gf01_slot15_rc=$?"
"$M3" init_pool "$RDIR/pool_leg" leg16k >/dev/null
"$M3" coupled_admit_pyr "$RDIR/pool_leg" 8 "$RDIR/draft_P1.cml.xml" 1 0 100 P1; echo "gf01_leg_s8_refuse_rc=$?"
"$M3" mark_consumed "$RDIR/pool" 15; echo "gf02_no_backdoor_rc=$?"
"$M3" init_pool "$RDIR/pool_gf03" pyr64k >/dev/null
"$M3" coupled_admit_pyr "$RDIR/pool_gf03" 0 "$FX/a1.cml.xml" 1 0 100 WRONG >/dev/null
"$M4" commit_verified_actual "$RDIR/pool_gf03" "$RDIR/store_2row" WRONG 2 "$RDIR/store_2row/capsule_00000002.cml.xml"; echo "gf03_a_rc=$?"
"$M2" prepare_bundle_pyr "$RDIR/slot9" "$RDIR/store_gf03b" P1 101 "$FX/answers_v1.txt" "$RDIR/draft_P1_ep101.cml.xml" 1 0 pyr64k >/dev/null
"$CAP" seal "$RDIR/store_gf03b" "$RDIR/draft_P1_ep101.cml.xml" >/dev/null
"$M4" commit_verified_actual "$RDIR/pool" "$RDIR/store_gf03b" P1 1 "$RDIR/store_gf03b/capsule_00000001.cml.xml"; echo "gf03_b_rc=$?"

echo "=== GFR2-04: Heartbeat Decay Timing (9->st3, 10->st4 <=607B, 19->st4, 20->st0) ==="
"$CAP" seal "$RDIR/store_e2e" "$RDIR/draft_P1.cml.xml"; echo "seal_rc=$?"
"$M4" commit_verified_actual "$RDIR/pool" "$RDIR/store_e2e" P1 1 "$RDIR/store_e2e/capsule_00000001.cml.xml"; echo "commit_ok_rc=$?"
"$M3" coupled_tick "$RDIR/pool" 9; echo "beat9_rc=$?"
"$M3" inspect_slot "$RDIR/pool" 15
"$M3" coupled_tick "$RDIR/pool" 1; echo "beat10_compact_rc=$?"
"$M3" inspect_slot "$RDIR/pool" 15
"$M3" coupled_tick "$RDIR/pool" 9; echo "beat19_rc=$?"
"$M3" inspect_slot "$RDIR/pool" 15
"$M3" coupled_tick "$RDIR/pool" 1; echo "beat20_evict_rc=$?"
"$M3" inspect_slot "$RDIR/pool" 15

echo "=== GFR2-01: Duplicate Permanent Consumption AFTER Eviction (MUST REFUSE) ==="
"$M3" coupled_admit_pyr "$RDIR/pool" 15 "$RDIR/draft_P1.cml.xml" 1 0 100 P1; echo "readmit_rc=$?"
"$M4" commit_verified_actual "$RDIR/pool" "$RDIR/store_e2e" P1 1 "$RDIR/store_e2e/capsule_00000001.cml.xml"; echo "gfr2_01_dup_after_evict_rc=$?"

echo "=== GFR2-02: Paired A/B Recovery Agreement (Pool AND Commit agree on exact gen!) ==="
printf "CORRUPTED_NEWEST_B\n" > "$RDIR/pool/pool_state_b.txt"
"$M3" inspect_slot "$RDIR/pool" 15; echo "gfr2_02_pool_recover_rc=$?"
"$M4" status "$RDIR/pool" "$RDIR/store_e2e"; echo "gfr2_02_commit_recover_rc=$?"

echo "=== GFR2-03: Corrupted Working Memory (byte 0 flipped in arena -> MUST REFUSE) ==="
"$M3" init_pool "$RDIR/pool_mem" pyr64k >/dev/null
"$M3" coupled_admit_pyr "$RDIR/pool_mem" 0 "$RDIR/draft_P1.cml.xml" 1 0 100 P1 >/dev/null
# Flip byte 0 of pool_arena_b.bin (the newest paired arena)
printf "X" | dd of="$RDIR/pool_mem/pool_arena_b.bin" bs=1 count=1 conv=notrunc 2>/dev/null
"$M4" commit_verified_actual "$RDIR/pool_mem" "$RDIR/store_e2e" P1 1 "$RDIR/store_e2e/capsule_00000001.cml.xml"; echo "gfr2_03_corrupt_mem_rc=$?"

echo "=== P10.1..5: 17 DISTINCT B01-B17 IDENTITY MATRIX LIFECYCLES (commits=17 chain_rows=17) ==="
"$M3" init_pool "$RDIR/pool_17" pyr64k >/dev/null
"$M3" load_protected_pyr "$RDIR/pool_17" 9 "$RDIR/slot9/anchor.cml.xml" 1 0 100 anchor_v3 >/dev/null
for c in $(seq 1 17); do
  bid=$(printf "B%02d" "$c")
  ep=$((100 + c))
  cid8=$(printf "%08d" "$c")
  # Generate distinct batch context file for B01..B17
  printf "call_%s_01 ok\ncall_%s_02 ok\ncall_%s_03 ok\ncall_%s_04 ok\ncall_%s_05 ok\ncall_%s_06 ok\ncall_%s_07 ok\ncall_%s_08 ok\ncall_%s_09 ok\ncall_%s_10 ok\n" \
    "$bid" "$bid" "$bid" "$bid" "$bid" "$bid" "$bid" "$bid" "$bid" "$bid" > "$RDIR/slot9_b17/batch_${bid}.ctx"
  "$M2" prepare_bundle_pyr "$RDIR/slot9_b17" "$RDIR/store_17" "$bid" "$ep" "$FX/answers_v1.txt" "$RDIR/draft_${bid}.cml.xml" 1 0 pyr64k >/dev/null || { echo "FAIL prep $bid"; exit 1; }
  "$M3" coupled_admit_pyr "$RDIR/pool_17" 0 "$RDIR/draft_${bid}.cml.xml" 1 0 "$ep" "$bid" >/dev/null || { echo "FAIL admit $bid"; exit 1; }
  "$CAP" seal "$RDIR/store_17" "$RDIR/draft_${bid}.cml.xml" >/dev/null || { echo "FAIL seal $bid"; exit 1; }
  "$M4" commit_verified_actual "$RDIR/pool_17" "$RDIR/store_17" "$bid" "$c" "$RDIR/store_17/capsule_${cid8}.cml.xml" >/dev/null || { echo "FAIL commit $bid"; exit 1; }
  "$M3" coupled_tick "$RDIR/pool_17" 10 >/dev/null || { echo "FAIL tick10 $bid"; exit 1; }
  "$M3" coupled_tick "$RDIR/pool_17" 10 >/dev/null || { echo "FAIL tick20 $bid"; exit 1; }
done
"$M4" status "$RDIR/pool_17" "$RDIR/store_17"; echo "b01_b17_17cycle_rc=$?"
