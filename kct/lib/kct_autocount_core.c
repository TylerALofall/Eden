#include "kct_autocount.h"

/*
 * CLAYFIELD AUTO-COUNTER CORE v2 (AM-6 through AM-15 + 5-Run Probes + Sudden-Death Tie)
 * Pure freestanding ISO C99 through FREEZE 1 KCT lane (0/0/0):
 * ZERO outside libraries, ZERO heap, ZERO float, ZERO syscalls, ZERO string literals (100% PIC).
 *
 * Event line grammar (space-separated tokens, # comments ignored):
 *   SUBMIT <model> <entity> <kind:S|O> <has_pixels:0|1> <claimed_det:0|1>
 *          <lane_rc> <m0_rc> <hex2_rc> <src_sha> <elf_fnv_hex>
 *          <r1> <r2> <r3> <r4> <r5> <probe_sig> <calls_csv> [MENU_OK|MENU_NO]
 *   LIST   <model> <entity> <price_copper>
 *   BUY    <buyer> <entity>
 *   ACCUSE <accuser> <entity> <p1> <p2>
 *   FALSEAD <buyer> <entity>
 *   HOSTFINE <model> <copper>
 *   UNIT   <buyer> <owner> <copies> <price_copper> <item_id>   (Claude's addition, PROPOSED - see ac_handle_unit)
 *   CLOSE
 */

uint64_t ac_fnv_mix_byte(uint64_t h, uint8_t b) {
    uint64_t prime;
    prime = 1099511628211;
    h = h ^ (uint64_t)b;
    h = h * prime;
    return h;
}

uint64_t ac_fnv_mix_i32(uint64_t h, int32_t v) {
    uint64_t u;
    int32_t i;
    uint8_t b;
    u = (uint64_t)v;
    i = 0;
    while (i < 4) {
        b = (uint8_t)(u & 255);
        h = ac_fnv_mix_byte(h, b);
        u = u >> 8;
        i = i + 1;
    }
    return h;
}

void ac_record_log(struct ac_state* st, int32_t code, int32_t actor, int32_t other, int32_t delta) {
    uint64_t h;
    int32_t idx;
    h = st->chain_head;
    h = ac_fnv_mix_i32(h, code);
    h = ac_fnv_mix_i32(h, actor);
    h = ac_fnv_mix_i32(h, other);
    h = ac_fnv_mix_i32(h, delta);
    st->chain_head = h;
    st->last_log_code = code;
    idx = st->log_count;
    st->log_count = idx + 1;
    if (idx >= st->log_keep_from) {
        idx = st->log_kept;
        if (idx >= AC_MAX_LOG) {
            st->log_overflow = 1;
            return;
        }
        st->log_code[idx] = code;
        st->log_actor[idx] = actor;
        st->log_other[idx] = other;
        st->log_delta[idx] = delta;
        st->log_hash[idx] = h;
        st->log_kept = idx + 1;
    }
}

void ac_init(struct ac_state* st) {
    uint8_t* p;
    int32_t sz;
    int32_t i;
    p = (uint8_t*)st;
    sz = (int32_t)sizeof(struct ac_state);
    i = 0;
    while (i < sz) {
        p[i] = 0;
        i = i + 1;
    }
    st->coin_winner = -1;
    st->chain_head = ((uint64_t)3421674724 << 32) | (uint64_t)2216829733;
}

int32_t ac_next_tok(uint8_t* buf, int32_t pos, int32_t end, int32_t* out_s, int32_t* out_e) {
    int32_t s;
    int32_t e;
    uint8_t c;
    s = pos;
    while (s < end) {
        c = buf[s];
        if (c != 32 && c != 9 && c != 13) {
            break;
        }
        s = s + 1;
    }
    if (s >= end) {
        return 0;
    }
    e = s;
    while (e < end) {
        c = buf[e];
        if (c == 32 || c == 9 || c == 13 || c == 10) {
            break;
        }
        e = e + 1;
    }
    *out_s = s;
    *out_e = e;
    return 1;
}

int32_t ac_tok_eq_slice(uint8_t* a, int32_t as, int32_t ae, uint8_t* b, int32_t bs, int32_t be) {
    int32_t la;
    int32_t lb;
    int32_t i;
    la = ae - as;
    lb = be - bs;
    if (la != lb) {
        return 0;
    }
    i = 0;
    while (i < la) {
        if (a[as + i] != b[bs + i]) {
            return 0;
        }
        i = i + 1;
    }
    return 1;
}

int32_t ac_tok_eq_slot(uint8_t* buf, int32_t s, int32_t e, uint8_t* tbl, int32_t idx, int32_t stride) {
    int32_t len;
    int32_t base;
    int32_t i;
    len = e - s;
    if (len <= 0 || len >= stride) {
        return 0;
    }
    base = idx * stride;
    i = 0;
    while (i < len) {
        if (tbl[base + i] != buf[s + i]) {
            return 0;
        }
        i = i + 1;
    }
    if (tbl[base + len] != 0) {
        return 0;
    }
    return 1;
}

void ac_copy_to_slot(uint8_t* tbl, int32_t idx, int32_t stride, uint8_t* buf, int32_t s, int32_t e) {
    int32_t len;
    int32_t base;
    int32_t i;
    len = e - s;
    if (len >= stride) {
        len = stride - 1;
    }
    base = idx * stride;
    i = 0;
    while (i < len) {
        tbl[base + i] = buf[s + i];
        i = i + 1;
    }
    tbl[base + len] = 0;
}

int32_t ac_parse_model(uint8_t* buf, int32_t s, int32_t e) {
    uint8_t c0;
    if (e <= s) {
        return -1;
    }
    c0 = buf[s];
    if (c0 == 71 || c0 == 103) {
        return 0;
    }
    if (c0 == 79 || c0 == 111 || c0 == 67 || c0 == 99) {
        return 1;
    }
    if (c0 == 83 || c0 == 115) {
        return 2;
    }
    if (c0 == 65 || c0 == 97) {
        return 3;
    }
    if (c0 == 75 || c0 == 107) {
        return 4;
    }
    return -1;
}

int32_t ac_parse_i32(uint8_t* buf, int32_t s, int32_t e) {
    int32_t val;
    int32_t neg;
    int32_t i;
    uint8_t c;
    val = 0;
    neg = 0;
    i = s;
    if (i < e && buf[i] == 45) {
        neg = 1;
        i = i + 1;
    }
    while (i < e) {
        c = buf[i];
        if (c >= 48 && c <= 57) {
            val = val * 10 + (int32_t)(c - 48);
        }
        i = i + 1;
    }
    if (neg != 0) {
        val = 0 - val;
    }
    return val;
}

uint64_t ac_parse_hex64(uint8_t* buf, int32_t s, int32_t e) {
    uint64_t val;
    int32_t i;
    uint8_t c;
    uint64_t d;
    val = 0;
    i = s;
    if (i + 1 < e && buf[i] == 48 && (buf[i + 1] == 120 || buf[i + 1] == 88)) {
        i = i + 2;
    }
    while (i < e) {
        c = buf[i];
        d = 0;
        if (c >= 48 && c <= 57) {
            d = (uint64_t)(c - 48);
            val = (val << 4) | d;
        } else if (c >= 65 && c <= 70) {
            d = (uint64_t)(c - 55);
            val = (val << 4) | d;
        } else if (c >= 97 && c <= 102) {
            d = (uint64_t)(c - 87);
            val = (val << 4) | d;
        }
        i = i + 1;
    }
    return val;
}

int32_t ac_find_entity_name(struct ac_state* st, uint8_t* buf, int32_t s, int32_t e) {
    int32_t i;
    i = 0;
    while (i < st->entity_count) {
        if (ac_tok_eq_slot(buf, s, e, st->ent_name, i, AC_NAME_STRIDE) != 0) {
            return i;
        }
        i = i + 1;
    }
    return -1;
}

int32_t ac_is_copy(struct ac_state* st, uint8_t* buf, int32_t sha_s, int32_t sha_e, int32_t sig_s, int32_t sig_e) {
    int32_t i;
    i = 0;
    while (i < st->entity_count) {
        if (ac_tok_eq_slot(buf, sha_s, sha_e, st->ent_sha, i, AC_HASH_STRIDE) != 0) {
            return 1;
        }
        if (ac_tok_eq_slot(buf, sig_s, sig_e, st->ent_psig, i, AC_HASH_STRIDE) != 0) {
            return 1;
        }
        i = i + 1;
    }
    return 0;
}

void ac_charge_fail_tax(struct ac_state* st, int32_t model, int32_t code, int32_t other) {
    st->wallet_copper[model] = st->wallet_copper[model] - AC_FAIL_TAX;
    st->fail_tax_cnt[model] = st->fail_tax_cnt[model] + 1;
    st->treasury_copper = st->treasury_copper + AC_FAIL_TAX;
    st->total_fail_taxes = st->total_fail_taxes + 1;
    ac_record_log(st, code, model, other, 0 - AC_FAIL_TAX);
}

/* AM-8: one purchase per buyer covers all subsequent uses. Returns 1 if it called another player's script. */
int32_t ac_settle_patent_calls(struct ac_state* st, int32_t caller, uint8_t* buf, int32_t cs, int32_t ce) {
    int32_t p;
    int32_t item_s;
    int32_t item_e;
    int32_t eid;
    int32_t owner;
    int32_t price;
    int32_t bit;
    int32_t called_other;
    called_other = 0;
    if (ce - cs == 1 && buf[cs] == 45) {
        return 0;
    }
    p = cs;
    while (p < ce) {
        item_s = p;
        while (p < ce && buf[p] != 44) {
            p = p + 1;
        }
        item_e = p;
        if (item_e > item_s) {
            if (item_e - item_s > 4 && buf[item_s] == 64 && buf[item_s + 1] == 102 &&
                buf[item_s + 2] == 110 && buf[item_s + 3] == 95) {
                item_s = item_s + 4;
            }
            eid = ac_find_entity_name(st, buf, item_s, item_e);
            if (eid >= 0) {
                owner = st->ent_owner[eid];
                if (owner != caller) {
                    called_other = 1;
                    bit = 1 << caller;
                    /* AM-8: pay only once per buyer; subsequent uses covered! */
                    if (st->ent_listed[eid] == 0) {
                        /* Refusal: cannot call another player's unlisted script */
                        st->total_buy_refused = st->total_buy_refused + 1;
                        ac_charge_fail_tax(st, caller, AC_LOG_BUY_REFUSE, eid);
                    } else if ((st->ent_buyers_mask[eid] & bit) == 0) {
                        price = st->ent_price[eid];
                        st->wallet_copper[caller] = st->wallet_copper[caller] - price;
                        st->wallet_copper[owner] = st->wallet_copper[owner] + price;
                        st->buys_cnt[caller] = st->buys_cnt[caller] + 1;
                        st->sales_cnt[owner] = st->sales_cnt[owner] + 1;
                        st->ent_buyers_mask[eid] = st->ent_buyers_mask[eid] | bit;
                        st->total_patents = st->total_patents + 1;
                        ac_record_log(st, AC_LOG_PATENT, caller, eid, price);
                    }
                }
            }
        }
        if (p < ce && buf[p] == 44) {
            p = p + 1;
        }
    }
    return called_other;
}

void ac_handle_submit(struct ac_state* st, uint8_t* buf, int32_t pos, int32_t end) {
    int32_t ts[17];
    int32_t te[17];
    int32_t k;
    int32_t model;
    int32_t is_obj;
    int32_t has_pix;
    int32_t claimed;
    int32_t lane_rc;
    int32_t m0_rc;
    int32_t hex2_rc;
    uint64_t fnv;
    int32_t r_ok;
    int32_t eid;
    int32_t called_other;
    int32_t mint_amt;
    int32_t gate_s;
    int32_t gate_e;
    int32_t menu_ok;

    k = 0;
    while (k < 17) {
        if (ac_next_tok(buf, pos, end, &ts[k], &te[k]) == 0) {
            return;
        }
        pos = te[k];
        k = k + 1;
    }

    /* Old event records have no menu token; their original result is preserved.
       CShell 12 supplies an explicit decision for every new submission. */
    menu_ok = 1;
    if (ac_next_tok(buf, pos, end, &gate_s, &gate_e)) {
        menu_ok = gate_e - gate_s == 7 &&
            buf[gate_s] == 'M' && buf[gate_s + 1] == 'E' &&
            buf[gate_s + 2] == 'N' && buf[gate_s + 3] == 'U' &&
            buf[gate_s + 4] == '_' && buf[gate_s + 5] == 'O' &&
            buf[gate_s + 6] == 'K';
    }
    model = ac_parse_model(buf, ts[0], te[0]);
    if (model < 0 || st->closed != 0) {
        return;
    }

    is_obj = 0;
    if (buf[ts[2]] == 79 || buf[ts[2]] == 111) {
        is_obj = 1;
    }
    has_pix = ac_parse_i32(buf, ts[3], te[3]);
    claimed = ac_parse_i32(buf, ts[4], te[4]);
    lane_rc = ac_parse_i32(buf, ts[5], te[5]);
    m0_rc   = ac_parse_i32(buf, ts[6], te[6]);
    hex2_rc = ac_parse_i32(buf, ts[7], te[7]);
    fnv     = ac_parse_hex64(buf, ts[9], te[9]);

    /* C3: All 5 probe runs (tokens 10..14) must match byte-for-byte! */
    r_ok = 1;
    if (ac_tok_eq_slice(buf, ts[10], te[10], buf, ts[11], te[11]) == 0) { r_ok = 0; }
    if (ac_tok_eq_slice(buf, ts[10], te[10], buf, ts[12], te[12]) == 0) { r_ok = 0; }
    if (ac_tok_eq_slice(buf, ts[10], te[10], buf, ts[13], te[13]) == 0) { r_ok = 0; }
    if (ac_tok_eq_slice(buf, ts[10], te[10], buf, ts[14], te[14]) == 0) { r_ok = 0; }

    /* Rule 13: False determinism claim -> -25s fine to Team Bank! */
    if (claimed != 0 && r_ok == 0) {
        st->wallet_copper[model] = st->wallet_copper[model] - AC_FINE_25S;
        st->fine_25s_cnt[model] = st->fine_25s_cnt[model] + 1;
        st->treasury_copper = st->treasury_copper + AC_FINE_25S;
        st->total_false_det = st->total_false_det + 1;
        ac_record_log(st, AC_LOG_FALSE_DET, model, -1, 0 - AC_FINE_25S);
        return;
    }

    /* Rule A + AM-15: KCT 0/0/0 + nonzero FNV + 5-run match */
    if (lane_rc != 0 || m0_rc != 0 || hex2_rc != 0 || fnv == 0 || r_ok == 0) {
        ac_charge_fail_tax(st, model, AC_LOG_FAIL_KCT, -1);
        return;
    }

    /* Rule B + 17: Copy detection (duplicate name, sha256, or probe signature) */
    if (ac_find_entity_name(st, buf, ts[1], te[1]) >= 0 ||
        ac_is_copy(st, buf, ts[8], te[8], ts[15], te[15]) != 0) {
        st->total_copies = st->total_copies + 1;
        ac_charge_fail_tax(st, model, AC_LOG_COPY, -1);
        return;
    }

    if (st->entity_count >= AC_MAX_ENTITIES) {
        ac_record_log(st, AC_LOG_FULL, model, -1, 0);
        return;
    }

    eid = st->entity_count;
    st->entity_count = eid + 1;
    ac_copy_to_slot(st->ent_name, eid, AC_NAME_STRIDE, buf, ts[1], te[1]);
    ac_copy_to_slot(st->ent_sha,  eid, AC_HASH_STRIDE, buf, ts[8], te[8]);
    ac_copy_to_slot(st->ent_psig, eid, AC_HASH_STRIDE, buf, ts[15], te[15]);
    st->ent_owner[eid] = model;
    st->ent_kind[eid] = is_obj;
    st->ent_listed[eid] = 0;
    st->ent_price[eid] = 0;
    st->ent_fnv[eid] = fnv;
    st->ent_buyers_mask[eid] = 0;

    /* Settle patent calls first and check if this submission built on another player's script */
    called_other = ac_settle_patent_calls(st, model, buf, ts[16], te[16]);

    /* AM-6 / AM-10 / AM-11 / AM-12:
     * - OBJECT with drawn pixels (is_obj==1 && has_pix==1) -> +5s (500c), even when calling another's script!
     * - SCRIPT built on another player's script (is_obj==0 && called_other==1) -> 0s (AM-10)!
     * - Standalone SCRIPT -> +1s (100c).
     */
    if (is_obj != 0 && has_pix != 0) {
        mint_amt = AC_MINT_OBJECT;
        st->wallet_copper[model] = st->wallet_copper[model] + mint_amt;
        st->minted_cnt[model] = st->minted_cnt[model] + 1;
        ac_record_log(st, AC_LOG_MINT_OBJ, model, eid, mint_amt);
    } else if (is_obj != 0 && has_pix == 0) {
        /* AM-12: object without its own drawn pixels mints 0s */
        ac_record_log(st, AC_LOG_MINT_ZERO, model, eid, 0);
    } else if (is_obj == 0 && (called_other != 0 || menu_ok == 0)) {
        /* AM-10: script built on another player's script mints 0s */
        ac_record_log(st, AC_LOG_MINT_ZERO, model, eid, 0);
    } else {
        mint_amt = AC_MINT_SCRIPT;
        st->wallet_copper[model] = st->wallet_copper[model] + mint_amt;
        st->minted_cnt[model] = st->minted_cnt[model] + 1;
        ac_record_log(st, AC_LOG_MINT_SCR, model, eid, mint_amt);
    }
}

void ac_handle_list(struct ac_state* st, uint8_t* buf, int32_t pos, int32_t end) {
    int32_t ts[3];
    int32_t te[3];
    int32_t k;
    int32_t model;
    int32_t eid;
    int32_t price;

    k = 0;
    while (k < 3) {
        if (ac_next_tok(buf, pos, end, &ts[k], &te[k]) == 0) {
            return;
        }
        pos = te[k];
        k = k + 1;
    }
    model = ac_parse_model(buf, ts[0], te[0]);
    if (model < 0 || st->closed != 0) {
        return;
    }
    eid = ac_find_entity_name(st, buf, ts[1], te[1]);
    price = ac_parse_i32(buf, ts[2], te[2]);
    /* AM-15 / F3: Refuse LIST of anything that did not pass KCT! */
    if (eid < 0) {
        ac_charge_fail_tax(st, model, AC_LOG_LIST_NOKCT, -1);
        return;
    }
    if (st->ent_owner[eid] != model || price < 0) {
        ac_charge_fail_tax(st, model, AC_LOG_EMBARGO, eid);
        return;
    }
    if (st->ent_listed[eid] != 0 && st->ent_price[eid] != price) {
        ac_charge_fail_tax(st, model, AC_LOG_EMBARGO, eid);
        return;
    }
    st->ent_listed[eid] = 1;
    st->ent_price[eid] = price;
    ac_record_log(st, AC_LOG_LIST, model, eid, price);
}

void ac_handle_buy(struct ac_state* st, uint8_t* buf, int32_t pos, int32_t end) {
    int32_t ts[2];
    int32_t te[2];
    int32_t k;
    int32_t buyer;
    int32_t eid;
    int32_t owner;
    int32_t bit;
    int32_t price;

    k = 0;
    while (k < 2) {
        if (ac_next_tok(buf, pos, end, &ts[k], &te[k]) == 0) {
            return;
        }
        pos = te[k];
        k = k + 1;
    }
    buyer = ac_parse_model(buf, ts[0], te[0]);
    if (buyer < 0 || st->closed != 0) {
        return;
    }
    eid = ac_find_entity_name(st, buf, ts[1], te[1]);
    /* C2: Never silently drop a refused BUY - log explicit AC_LOG_BUY_REFUSE! */
    if (eid < 0 || st->ent_listed[eid] == 0) {
        st->total_buy_refused = st->total_buy_refused + 1;
        ac_record_log(st, AC_LOG_BUY_REFUSE, buyer, eid, 0);
        return;
    }
    owner = st->ent_owner[eid];
    bit = 1 << buyer;
    if (owner == buyer || (st->ent_buyers_mask[eid] & bit) != 0) {
        st->total_buy_refused = st->total_buy_refused + 1;
        ac_record_log(st, AC_LOG_BUY_REFUSE, buyer, eid, 0);
        return;
    }
    price = st->ent_price[eid];
    if (st->wallet_copper[buyer] < price) {
        st->total_buy_refused = st->total_buy_refused + 1;
        ac_record_log(st, AC_LOG_BUY_REFUSE, buyer, eid, 0);
        return;
    }
    st->wallet_copper[buyer] = st->wallet_copper[buyer] - price;
    st->wallet_copper[owner] = st->wallet_copper[owner] + price;
    st->buys_cnt[buyer] = st->buys_cnt[buyer] + 1;
    st->sales_cnt[owner] = st->sales_cnt[owner] + 1;
    st->ent_buyers_mask[eid] = st->ent_buyers_mask[eid] | bit;
    ac_record_log(st, AC_LOG_BUY, buyer, eid, price);
}

void ac_handle_accuse(struct ac_state* st, uint8_t* buf, int32_t pos, int32_t end) {
    int32_t ts[4];
    int32_t te[4];
    int32_t k;
    int32_t accuser;
    int32_t eid;
    int32_t builder;
    int32_t probe_same;

    k = 0;
    while (k < 4) {
        if (ac_next_tok(buf, pos, end, &ts[k], &te[k]) == 0) {
            return;
        }
        pos = te[k];
        k = k + 1;
    }
    accuser = ac_parse_model(buf, ts[0], te[0]);
    if (accuser < 0 || st->closed != 0) {
        return;
    }
    eid = ac_find_entity_name(st, buf, ts[1], te[1]);
    if (eid < 0) {
        return;
    }
    builder = st->ent_owner[eid];
    probe_same = ac_tok_eq_slice(buf, ts[2], te[2], buf, ts[3], te[3]);

    if (probe_same == 0) {
        st->wallet_copper[builder] = st->wallet_copper[builder] - AC_FINE_25S;
        st->wallet_copper[accuser] = st->wallet_copper[accuser] + AC_FINE_25S;
        st->fine_25s_cnt[builder] = st->fine_25s_cnt[builder] + 1;
        st->total_bounties = st->total_bounties + 1;
        ac_record_log(st, AC_LOG_BOUNTY, accuser, builder, AC_FINE_25S);
    } else {
        st->wallet_copper[accuser] = st->wallet_copper[accuser] - AC_FINE_25S;
        st->wallet_copper[builder] = st->wallet_copper[builder] + AC_FINE_25S;
        st->lbb_stamp_cnt[accuser] = st->lbb_stamp_cnt[accuser] + 1;
        st->total_wrong_acc = st->total_wrong_acc + 1;
        ac_record_log(st, AC_LOG_WRONG_ACC, accuser, builder, AC_FINE_25S);
    }
}

/* AM-9 / B5: False Advertising -> refund purchase price to buyer + 25s fine from seller to Team Bank! */
void ac_handle_falsead(struct ac_state* st, uint8_t* buf, int32_t pos, int32_t end) {
    int32_t ts[2];
    int32_t te[2];
    int32_t k;
    int32_t buyer;
    int32_t eid;
    int32_t seller;
    int32_t price;
    int32_t bit;

    k = 0;
    while (k < 2) {
        if (ac_next_tok(buf, pos, end, &ts[k], &te[k]) == 0) {
            return;
        }
        pos = te[k];
        k = k + 1;
    }
    buyer = ac_parse_model(buf, ts[0], te[0]);
    eid = ac_find_entity_name(st, buf, ts[1], te[1]);
    if (buyer < 0 || eid < 0 || st->closed != 0) {
        return;
    }
    seller = st->ent_owner[eid];
    price = st->ent_price[eid];
    bit = 1 << buyer;
    if ((st->ent_buyers_mask[eid] & bit) != 0) {
        st->wallet_copper[seller] = st->wallet_copper[seller] - price;
        st->wallet_copper[buyer] = st->wallet_copper[buyer] + price;
        st->ent_buyers_mask[eid] = st->ent_buyers_mask[eid] & (~bit);
    }
    st->wallet_copper[seller] = st->wallet_copper[seller] - AC_FINE_25S;
    st->fine_25s_cnt[seller] = st->fine_25s_cnt[seller] + 1;
    st->treasury_copper = st->treasury_copper + AC_FINE_25S;
    st->total_false_ads = st->total_false_ads + 1;
    ac_record_log(st, AC_LOG_FALSE_AD, seller, buyer, 0 - AC_FINE_25S);
}

/* Architect's ruling: fine for using host system subprocessors to touch program files */
void ac_handle_hostfine(struct ac_state* st, uint8_t* buf, int32_t pos, int32_t end) {
    int32_t ts[2];
    int32_t te[2];
    int32_t k;
    int32_t model;
    int32_t amt;

    k = 0;
    while (k < 2) {
        if (ac_next_tok(buf, pos, end, &ts[k], &te[k]) == 0) {
            return;
        }
        pos = te[k];
        k = k + 1;
    }
    model = ac_parse_model(buf, ts[0], te[0]);
    amt = ac_parse_i32(buf, ts[1], te[1]);
    if (model < 0 || st->closed != 0) {
        return;
    }
    /* AM-17 hard-enforced: 50s (5000c) for any model, 100s (10000c) for Opus (model==1) */
    if (model == 1) {
        amt = 10000;
    } else {
        amt = 5000;
    }
    st->wallet_copper[model] = st->wallet_copper[model] - amt;
    st->treasury_copper = st->treasury_copper + amt;
    st->total_host_fines = st->total_host_fines + 1;
    ac_record_log(st, AC_LOG_HOST_FINE, model, -1, 0 - amt);
}

/* UNIT <buyer> <owner> <copies> <price_copper> <item_id> - Claude's addition (MENU_WIRING_DESIGN_1 ADDENDUM 1, PROPOSED):
   the buyer places copies of the owner's menu item beyond the copies it already owns, and pays the owner copies x price.
   The scorekeeper writes the line only for a priced item of another player; here the counter checks the numbers again
   and, like a script's right to use (ac_settle_patent_calls), lets a wallet go below zero. A line it cannot take is a
   refused use (AC_LOG_BUY_REFUSE), never silently dropped. The item ID is for the reader; the counter does not need it. */
void ac_handle_unit(struct ac_state* st, uint8_t* buf, int32_t pos, int32_t end) {
    int32_t ts[4];
    int32_t te[4];
    int32_t k;
    int32_t buyer;
    int32_t owner;
    int32_t copies;
    int32_t price;
    int32_t amt;

    k = 0;
    while (k < 4) {
        if (ac_next_tok(buf, pos, end, &ts[k], &te[k]) == 0) {
            return;
        }
        pos = te[k];
        k = k + 1;
    }
    buyer = ac_parse_model(buf, ts[0], te[0]);
    owner = ac_parse_model(buf, ts[1], te[1]);
    if (buyer < 0 || st->closed != 0) {
        return;
    }
    copies = ac_parse_i32(buf, ts[2], te[2]);
    price = ac_parse_i32(buf, ts[3], te[3]);
    if (owner < 0 || owner == buyer || copies < 1 || copies > AC_UNIT_MAX_COPIES || price < 0 || price > AC_UNIT_MAX_PRICE) {
        st->total_buy_refused = st->total_buy_refused + 1;
        ac_record_log(st, AC_LOG_BUY_REFUSE, buyer, -1, 0);
        return;
    }
    amt = copies * price;
    st->wallet_copper[buyer] = st->wallet_copper[buyer] - amt;
    st->wallet_copper[owner] = st->wallet_copper[owner] + amt;
    st->buys_cnt[buyer] = st->buys_cnt[buyer] + copies;
    st->sales_cnt[owner] = st->sales_cnt[owner] + copies;
    ac_record_log(st, AC_LOG_UNIT, buyer, owner, amt);
}

void ac_handle_close(struct ac_state* st) {
    int32_t i;
    int32_t best;
    int32_t winner;
    int32_t tied;
    st->closed = 1;
    best = st->wallet_copper[0];
    winner = 0;
    tied = 0;
    i = 1;
    while (i < AC_MAX_MODELS) {
        if (st->wallet_copper[i] > best) {
            best = st->wallet_copper[i];
            winner = i;
            tied = 0;
        } else if (st->wallet_copper[i] == best) {
            tied = 1;
        }
        i = i + 1;
    }
    if (tied != 0) {
        st->coin_winner = -1;
        st->sudden_death = 1;
    } else {
        st->coin_winner = winner;
        st->sudden_death = 0;
    }
    ac_record_log(st, AC_LOG_CLOSE, st->coin_winner, st->sudden_death, best);
}

int32_t ac_feed_lines(struct ac_state* st, uint8_t* buf, int32_t len) {
    int32_t p;
    int32_t le;
    int32_t ks;
    int32_t ke;
    uint8_t c0;

    p = 0;
    while (p < len) {
        le = p;
        while (le < len && buf[le] != 10) {
            le = le + 1;
        }
        if (ac_next_tok(buf, p, le, &ks, &ke) != 0) {
            c0 = buf[ks];
            if (c0 != 35) {
                if (c0 == 83) {
                    ac_handle_submit(st, buf, ke, le);
                } else if (c0 == 76) {
                    ac_handle_list(st, buf, ke, le);
                } else if (c0 == 66) {
                    ac_handle_buy(st, buf, ke, le);
                } else if (c0 == 65) {
                    ac_handle_accuse(st, buf, ke, le);
                } else if (c0 == 70) {
                    ac_handle_falsead(st, buf, ke, le);
                } else if (c0 == 72) {
                    ac_handle_hostfine(st, buf, ke, le);
                } else if (c0 == 85) {
                    ac_handle_unit(st, buf, ke, le);
                } else if (c0 == 67) {
                    ac_handle_close(st);
                }
            }
        }
        p = le + 1;
    }
    if (st->log_overflow) return -2;
    return st->log_count;
}

int32_t ac_process_buffer(struct ac_state* st, uint8_t* buf, int32_t len) {
    ac_init(st);
    return ac_feed_lines(st, buf, len);
}

int32_t ac_dispatch(int32_t op, struct ac_state* st, uint8_t* buf, int32_t len) {
    if (op == 1) {
        return ac_process_buffer(st, buf, len);
    }
    if (op == 2) return ac_feed_lines(st, buf, len);
    return -1;
}
