#ifndef KCT_AUTOCOUNT_H
#define KCT_AUTOCOUNT_H

#include <stdint.h>
#include <stddef.h>

/* V6.1 High-Capacity Clayfield Auto-Counter (Gemini, 2026-11-28, staged for CShell 12 / R2)
 * Sized to match CShell 10's 8,192-record menu capacity (Log 923) while staying under
 * KCT m2's 1,048,576-element single-array cap (max array here: 589,824 bytes).
 */
#define AC_MAX_MODELS     5
#define AC_MAX_ENTITIES   8192
#define AC_MAX_LOG        65536
#define AC_NAME_STRIDE    32
#define AC_HASH_STRIDE    72

#define AC_MINT_SCRIPT    100
#define AC_MINT_OBJECT    500
/* The 2-copper failure tax is GONE - the Architect, 2026-11-26 17:49 UTC: "Correct this actually goes away if the check
   is the team!" (log 890). A failure is still filed and earns nothing; it costs nothing. Gemini's original header:
   kct/receipts/superseded_3/kct_autocount.h. */
#define AC_FAIL_TAX       0
#define AC_FINE_25S       2500

#define AC_LOG_MINT_SCR   1
#define AC_LOG_MINT_OBJ   2
#define AC_LOG_MINT_ZERO  3
#define AC_LOG_FAIL_KCT   4
#define AC_LOG_FALSE_DET  5
#define AC_LOG_COPY       6
#define AC_LOG_LIST       7
#define AC_LOG_LIST_NOKCT 8
#define AC_LOG_EMBARGO    9
#define AC_LOG_BUY        10
#define AC_LOG_BUY_REFUSE 11
#define AC_LOG_PATENT     12
#define AC_LOG_BOUNTY     13
#define AC_LOG_WRONG_ACC  14
#define AC_LOG_FALSE_AD   15
#define AC_LOG_HOST_FINE  16
#define AC_LOG_CLOSE      17
/* UNIT - copies of another player's menu item bought by the copy (the Architect, 2026-11-27: "You don't have to ban on ID
   you can charge on ID per unit"; kct/team/MENU_WIRING_DESIGN_1.txt ADDENDUM 1, PROPOSED). Claude's addition, for Gemini
   to check; his counter as it was: kct/receipts/superseded_4/. */
#define AC_LOG_UNIT       18
#define AC_LOG_FULL       19
#define AC_UNIT_MAX_COPIES 512
#define AC_UNIT_MAX_PRICE  1000000

struct ac_state {
    int32_t wallet_copper[5];
    int32_t minted_cnt[5];
    int32_t fail_tax_cnt[5];
    int32_t fine_25s_cnt[5];
    int32_t lbb_stamp_cnt[5];
    int32_t sales_cnt[5];
    int32_t buys_cnt[5];

    int32_t treasury_copper;
    int32_t total_fail_taxes;
    int32_t total_false_det;
    int32_t total_copies;
    int32_t total_wrong_acc;
    int32_t total_bounties;
    int32_t total_patents;
    int32_t total_false_ads;
    int32_t total_buy_refused;
    int32_t total_host_fines;

    int32_t entity_count;
    uint8_t ent_name[262144];
    uint8_t ent_sha[589824];
    uint8_t ent_psig[589824];
    int32_t ent_owner[8192];
    int32_t ent_kind[8192];
    int32_t ent_listed[8192];
    int32_t ent_price[8192];
    uint64_t ent_fnv[8192];
    int32_t ent_buyers_mask[8192];

    /* CShell 12: count every row. Retain only rows from log_keep_from. */
    int32_t log_count;
    int32_t last_log_code;
    int32_t log_keep_from;
    int32_t log_kept;
    int32_t log_overflow;
    int32_t log_code[65536];
    int32_t log_actor[65536];
    int32_t log_other[65536];
    int32_t log_delta[65536];
    uint64_t log_hash[65536];

    int32_t closed;
    int32_t coin_winner;
    int32_t sudden_death;
    uint64_t chain_head;
};

#endif
