/* NOTE 101 - THE TUNNEL MAP v1.2 | KCT MENU | section KCT - KCT's own words, not GNU's (vote 8-B, log 494; word list published in kct/cc/stage1_3/STAGE1_3_DESIGN_NOTE.txt S1): read by kct_cc stage 1.3 after sections 1 and 2 - CANDIDATE until Kimi validates it. KCT_FDINFO_FP_HI and KCT_FDINFO_FP_LO are added only when an approved kct_fdinfo exists (votes 9-A, 10-A); until then every sys_fstat call is refused 68 */
/* MENU CONSTANT KCT_FDINFO_CAP | KCT | Astra's kct_fdinfo contract (kct/receipts/astra_round7/Astra_R7_7D_fdinfo_contract.txt): the 9-byte result record, kind + little-endian size */
#define KCT_FDINFO_CAP 9
/* MENU CONSTANT KCT_STAT_CAP | KCT | x86_64 struct stat, 144 bytes: kernel UAPI asm/stat.h lines 83-104 == glibc sizeof (kct/round7/probes/host_statlayout.c) */
#define KCT_STAT_CAP 144
/* MENU CONSTANT KCT_FDINFO_FP_HI | KCT | the approved kct_fdinfo (Gemini, round 11) - FNV-1a 64 of its 3977-byte canonical text, high half; produced by kct_cc stage 1.3 itself (log 511), APPROVED by K3 (2026-11-22); the text is kct/menu/kct_approved_fdinfo.m0 */
#define KCT_FDINFO_FP_HI 2725387075
/* MENU CONSTANT KCT_FDINFO_FP_LO | KCT | the same receipt, low half */
#define KCT_FDINFO_FP_LO 1720595564
/* MENU CONSTANT KCT_ARGC_FP_HI | KCT | the approved kct_argc (Gemini, round 15) - FNV-1a 64 of its 563-byte canonical text, high half; produced by kct_cc stage 1.4 itself (log 541-542), APPROVED by K3 (2026-11-22); the text is kct/menu/kct_approved_argc.m0 */
#define KCT_ARGC_FP_HI 664496214
/* MENU CONSTANT KCT_ARGC_FP_LO | KCT | the same receipt, low half */
#define KCT_ARGC_FP_LO 2671740141
/* MENU CONSTANT KCT_ARG_FP_HI | KCT | the approved kct_arg (Gemini, round 15) - FNV-1a 64 of its 2928-byte canonical text, high half; produced by kct_cc stage 1.4 itself, APPROVED by K3 (2026-11-22); the text is kct/menu/kct_approved_arg.m0 */
#define KCT_ARG_FP_HI 3864504975
/* MENU CONSTANT KCT_ARG_FP_LO | KCT | the same receipt, low half */
#define KCT_ARG_FP_LO 2118673754
