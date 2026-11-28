/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT MENU | section KCT - KCT's own words, not GNU's (vote 8-B, log 494; word list published in kct/cc/stage1_3/STAGE1_3_DESIGN_NOTE.txt S1): read by kct_cc stage 1.3 after sections 1 and 2 - CANDIDATE until Kimi validates it. KCT_FDINFO_FP_HI and KCT_FDINFO_FP_LO are added only when an approved kct_fdinfo exists (votes 9-A, 10-A); until then every sys_fstat call is refused 68 */
/* MENU CONSTANT KCT_FDINFO_CAP | KCT | Astra's kct_fdinfo contract (kct/receipts/astra_round7/Astra_R7_7D_fdinfo_contract.txt): the 9-byte result record, kind + little-endian size */
#define KCT_FDINFO_CAP 9
/* MENU CONSTANT KCT_STAT_CAP | KCT | x86_64 struct stat, 144 bytes: kernel UAPI asm/stat.h lines 83-104 == glibc sizeof (kct/round7/probes/host_statlayout.c) */
#define KCT_STAT_CAP 144
/* MENU CONSTANT KCT_FDINFO_FP_HI | KCT | the approved kct_fdinfo (Gemini, round 11) - FNV-1a 64 of its 3977-byte canonical text, high half; produced by kct_cc stage 1.3 itself (log 511), APPROVED by K3 (2026-11-22); the text is kct/menu/kct_approved_fdinfo.m0 */
#define KCT_FDINFO_FP_HI 2725387075
/* MENU CONSTANT KCT_FDINFO_FP_LO | KCT | the same receipt, low half */
#define KCT_FDINFO_FP_LO 1720595564
/* TEST TREE ONLY - the KCT section as it stood before Gemini's kct_argc/kct_arg were approved (log 548), plus the stand-in pair's receipts; STAGE14_CHECKS.sh copies it OVER the temporary tree's section (appending would give the installed words a second meaning, 67) */
#define KCT_ARGC_FP_HI 115034327
#define KCT_ARGC_FP_LO 2959175703
#define KCT_ARG_FP_HI 1585559742
#define KCT_ARG_FP_LO 3356312488
