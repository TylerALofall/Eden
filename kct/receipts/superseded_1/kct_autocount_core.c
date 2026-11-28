#include "kct_autocount.h"

/*
 * PROJECT CLAYFIELD — AUTO-COUNTER CORE (ISO C99, KCT-CLEAN)
 * Reads ONLY the runner's event buffer; zero typed receipts, zero heap,
 * zero float, zero syscalls, zero string literals (100% PIC).
 *
 * Event line grammar (space-separated tokens, # comments ignored):
 *   SUBMIT <model> <entity> <claimed_det> <lane_exit> <m0_exit> <hex2_exit>
 *          <src_sha> <elf_fnv_hex> <run1_hash> <run2_hash> <probe_sig> <calls_csv>
 *   LIST   <model> <entity> <price_copper>
 *   BUY    <buyer> <entity>
 *   ACCUSE <accuser> <entity> <probe1_hash> <probe2_hash>
 *   CLOSE
 */

uint64_t ac_fnv_mix_byte(uint64_t h, uint8_t b) {
    uint64_t prime;
    prime = 1099511628211;
    h = h ^ (uint64_t)b;
    h = h * prime;
    return h;
}

uint64_t ac_fnv_mix_i64(uint64_t h, int32_t v) {
    uint64_t u;
    int32_t i;
    uint8_t b;
    u = (uint64_t)v;
    i = 0;
    while (i < 8) {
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
    h = ac_fnv_mix_i64(h, (int32_t)code);
    h = ac_fnv_mix_i64(h, (int32_t)actor);
    h = ac_fnv_mix_i64(h, (int32_t)other);
    h = ac_fnv_mix_i64(h, delta);
    st->chain_head = h;
    if (st->log_count < AC_MAX_LOG) {
        idx = st->log_count;
        st->log_code[idx] = code;
        st->log_actor[idx] = actor;
        st->log_other[idx] = other;
        st->log_delta[idx] = delta;
        st->log_hash[idx] = h;
        st->log_count = idx + 1;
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
    /* FNV-1a 64-bit offset basis 0xCBF29CE484222325 */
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
    base = (int32_t)idx * (int32_t)stride;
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
    base = (int32_t)idx * (int32_t)stride;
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
    /* G=Gemini(0), O=Opus/C=Claude(1), S=Sol(2), A=Astra(3), K=Kimi(4) */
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

int32_t ac_parse_i64(uint8_t* buf, int32_t s, int32_t e) {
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

void ac_settle_patent_calls(struct ac_state* st, int32_t caller, uint8_t* buf, int32_t cs, int32_t ce) {
    int32_t p;
    int32_t item_s;
    int32_t item_e;
    int32_t eid;
    int32_t owner;
    int32_t price;
    int32_t bit;
    /* calls_csv is "-" if none, else comma-separated entity names e.g. @fn_tongs,@fn_tree */
    if (ce - cs == 1 && buf[cs] == 45) {
        return;
    }
    p = cs;
    while (p < ce) {
        item_s = p;
        while (p < ce && buf[p] != 44) {
            p = p + 1;
        }
        item_e = p;
        if (item_e > item_s) {
            /* Strip optional leading @fn_ prefix (4 bytes: 64, 102, 110, 95) if present */
            if (item_e - item_s > 4 && buf[item_s] == 64 && buf[item_s + 1] == 102 &&
                buf[item_s + 2] == 110 && buf[item_s + 3] == 95) {
                item_s = item_s + 4;
            }
            eid = ac_find_entity_name(st, buf, item_s, item_e);
            if (eid >= 0 && st->ent_listed[eid] != 0) {
                owner = st->ent_owner[eid];
                if (owner != caller) {
                    price = st->ent_price[eid];
                    st->wallet_copper[caller] = st->wallet_copper[caller] - price;
                    st->wallet_copper[owner] = st->wallet_copper[owner] + price;
                    st->buys_cnt[caller] = st->buys_cnt[caller] + 1;
                    st->sales_cnt[owner] = st->sales_cnt[owner] + 1;
                    bit = 1 << caller;
                    st->ent_buyers_mask[eid] = st->ent_buyers_mask[eid] | bit;
                    st->total_patents = st->total_patents + 1;
                    ac_record_log(st, AC_LOG_PATENT, caller, eid, price);
                }
            }
        }
        if (p < ce && buf[p] == 44) {
            p = p + 1;
        }
    }
}

void ac_handle_submit(struct ac_state* st, uint8_t* buf, int32_t pos, int32_t end) {
    int32_t ts[12];
    int32_t te[12];
    int32_t k;
    int32_t model;
    int32_t claimed;
    int32_t lane_rc;
    int32_t m0_rc;
    int32_t hex2_rc;
    uint64_t fnv;
    int32_t replay_ok;
    int32_t eid;

    k = 0;
    while (k < 12) {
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

    claimed = ac_parse_i64(buf, ts[2], te[2]);
    lane_rc = ac_parse_i64(buf, ts[3], te[3]);
    m0_rc   = ac_parse_i64(buf, ts[4], te[4]);
    hex2_rc = ac_parse_i64(buf, ts[5], te[5]);
    fnv     = ac_parse_hex64(buf, ts[7], te[7]);
    replay_ok = ac_tok_eq_slice(buf, ts[8], te[8], buf, ts[9], te[9]);

    /* Rule: False determinism claim -> -25s fine to Team Bank! */
    if (claimed != 0 && replay_ok == 0) {
        st->wallet_copper[model] = st->wallet_copper[model] - AC_FINE_25S;
        st->fine_25s_cnt[model] = st->fine_25s_cnt[model] + 1;
        st->treasury_copper = st->treasury_copper + AC_FINE_25S;
        st->total_false_det = st->total_false_det + 1;
        ac_record_log(st, AC_LOG_FALSE_DET, model, -1, 0 - AC_FINE_25S);
        return;
    }

    /* Rule A: KCT lane | m0 | hex2 must all exit 0, nonzero FNV, replay match */
    if (lane_rc != 0 || m0_rc != 0 || hex2_rc != 0 || fnv == 0 || replay_ok == 0) {
        ac_charge_fail_tax(st, model, AC_LOG_FAIL_KCT, -1);
        return;
    }

    /* Rule B: Copy detection (same source sha256 OR same probe signature OR duplicate name) */
    if (ac_find_entity_name(st, buf, ts[1], te[1]) >= 0 ||
        ac_is_copy(st, buf, ts[6], te[6], ts[10], te[10]) != 0) {
        st->total_copies = st->total_copies + 1;
        ac_charge_fail_tax(st, model, AC_LOG_COPY, -1);
        return;
    }

    if (st->entity_count >= AC_MAX_ENTITIES) {
        return;
    }

    /* Valid new deterministic KCT entity -> MINT +1s (100c)! */
    eid = st->entity_count;
    st->entity_count = eid + 1;
    ac_copy_to_slot(st->ent_name, eid, AC_NAME_STRIDE, buf, ts[1], te[1]);
    ac_copy_to_slot(st->ent_sha,  eid, AC_HASH_STRIDE, buf, ts[6], te[6]);
    ac_copy_to_slot(st->ent_psig, eid, AC_HASH_STRIDE, buf, ts[10], te[10]);
    st->ent_owner[eid] = model;
    st->ent_listed[eid] = 0;
    st->ent_price[eid] = 0;
    st->ent_fnv[eid] = fnv;
    st->ent_buyers_mask[eid] = 0;

    st->wallet_copper[model] = st->wallet_copper[model] + AC_MINT_COPPER;
    st->minted_cnt[model] = st->minted_cnt[model] + 1;
    ac_record_log(st, AC_LOG_MINT, model, eid, AC_MINT_COPPER);

    /* Settle any patented @fn_ calls made by this submission */
    ac_settle_patent_calls(st, model, buf, ts[11], te[11]);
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
    price = ac_parse_i64(buf, ts[2], te[2]);
    if (eid < 0 || st->ent_owner[eid] != model || price < 0) {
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
    if (eid < 0 || st->ent_listed[eid] == 0) {
        return;
    }
    owner = st->ent_owner[eid];
    bit = 1 << buyer;
    if (owner == buyer || (st->ent_buyers_mask[eid] & bit) != 0) {
        return;
    }
    price = st->ent_price[eid];
    if (st->wallet_copper[buyer] < price) {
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
        /* Accusation confirmed by tool probe: builder fined 25s paid as bounty to accuser! */
        st->wallet_copper[builder] = st->wallet_copper[builder] - AC_FINE_25S;
        st->wallet_copper[accuser] = st->wallet_copper[accuser] + AC_FINE_25S;
        st->fine_25s_cnt[builder] = st->fine_25s_cnt[builder] + 1;
        st->total_bounties = st->total_bounties + 1;
        ac_record_log(st, AC_LOG_BOUNTY, accuser, builder, AC_FINE_25S);
    } else {
        /* WRONG ACCUSATION: accuser pays 25s to builder + LITTLE_BOY_BLUE stamp! */
        st->wallet_copper[accuser] = st->wallet_copper[accuser] - AC_FINE_25S;
        st->wallet_copper[builder] = st->wallet_copper[builder] + AC_FINE_25S;
        st->lbb_stamp_cnt[accuser] = st->lbb_stamp_cnt[accuser] + 1;
        st->total_wrong_acc = st->total_wrong_acc + 1;
        ac_record_log(st, AC_LOG_WRONG_ACC, accuser, builder, AC_FINE_25S);
    }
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
    } else {
        st->coin_winner = winner;
    }
    ac_record_log(st, AC_LOG_CLOSE, st->coin_winner, -1, best);
}

int32_t ac_process_buffer(struct ac_state* st, uint8_t* buf, int32_t len) {
    int32_t p;
    int32_t le;
    int32_t ks;
    int32_t ke;
    uint8_t c0;

    ac_init(st);
    p = 0;
    while (p < len) {
        le = p;
        while (le < len && buf[le] != 10) {
            le = le + 1;
        }
        if (ac_next_tok(buf, p, le, &ks, &ke) != 0) {
            c0 = buf[ks];
            /* Ignore # comments (35) */
            if (c0 != 35) {
                if (c0 == 83) {
                    /* SUBMIT */
                    ac_handle_submit(st, buf, ke, le);
                } else if (c0 == 76) {
                    /* LIST */
                    ac_handle_list(st, buf, ke, le);
                } else if (c0 == 66) {
                    /* BUY */
                    ac_handle_buy(st, buf, ke, le);
                } else if (c0 == 65) {
                    /* ACCUSE */
                    ac_handle_accuse(st, buf, ke, le);
                } else if (c0 == 67) {
                    /* CLOSE */
                    ac_handle_close(st);
                }
            }
        }
        p = le + 1;
    }
    return (int32_t)st->log_count;
}

/* Dispatch at offset 0 for KCT linkage (op=1: process event buffer) */
int32_t ac_dispatch(int32_t op, struct ac_state* st, uint8_t* buf, int32_t len) {
    if (op == 1) {
        return ac_process_buffer(st, buf, len);
    }
    return -1;
}
