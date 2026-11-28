/*
 * kernel/shakti_slots.c
 *
 * Shakti 9-Slot MCP State Engine, Atomic Menu/Capsule Vault, Impact Scale,
 * and Red-Ink Corrected Slot 9 -> Convergence -> Library -> Desk -> Page Flow.
 *
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 */

#include "shakti_slots.h"

static void slot_copy_str(char *dst, size_t dst_cap, const char *src)
{
    size_t i = 0U;
    if (dst == NULL || dst_cap == 0U) {
        return;
    }
    if (src != NULL) {
        while (i + 1U < dst_cap && src[i] != '\0') {
            dst[i] = src[i];
            i++;
        }
    }
    while (i < dst_cap) {
        dst[i] = '\0';
        i++;
    }
}

static void msg_ring_init(struct shakti_msg_ring *r)
{
    uint32_t i;
    r->head = 0U;
    r->count = 0U;
    for (i = 0U; i < SHAKTI_MSG_QUEUE_CAP; i++) {
        slot_copy_str(r->items[i], SHAKTI_TEXT_MAX, "");
    }
}

static int msg_ring_push(struct shakti_msg_ring *r, const char *msg)
{
    uint32_t idx;
    if (r->count >= SHAKTI_MSG_QUEUE_CAP) {
        return SHAKTI_SLOT_ERR_FULL;
    }
    idx = (r->head + r->count) % SHAKTI_MSG_QUEUE_CAP;
    slot_copy_str(r->items[idx], SHAKTI_TEXT_MAX, msg);
    r->count++;
    return SHAKTI_SLOT_OK;
}

static int msg_ring_pop(struct shakti_msg_ring *r, char *out_buf, size_t out_cap)
{
    if (r->count == 0U) {
        return SHAKTI_SLOT_ERR_EMPTY;
    }
    slot_copy_str(out_buf, out_cap, r->items[r->head]);
    r->head = (r->head + 1U) % SHAKTI_MSG_QUEUE_CAP;
    r->count--;
    return SHAKTI_SLOT_OK;
}

void shakti_mcp_init(struct shakti_mcp *mcp, uint64_t owner_key, const char *shell_name)
{
    size_t i;
    if (mcp == NULL) {
        return;
    }
    mcp->owner_key = owner_key;
    mcp->epoch = 1ULL;
    mcp->heartbeat_count = 0ULL;
    slot_copy_str(mcp->goal, SHAKTI_TEXT_MAX, "");
    slot_copy_str(mcp->notebook, SHAKTI_NOTEBOOK_MAX, "");
    slot_copy_str(mcp->shell_name, SHAKTI_TEXT_MAX,
                  (shell_name != NULL) ? shell_name : "shakti-shell");

    for (i = 0U; i < SHAKTI_CAPSULE_CAP; i++) {
        mcp->library[i].id = 0U;
        mcp->library[i].trained_epoch = 0ULL;
        mcp->library[i].in_use = 0U;
        mcp->library[i].converged = 0U;
        slot_copy_str(mcp->library[i].menu_name, SHAKTI_TEXT_MAX, "");
        slot_copy_str(mcp->library[i].tool_name, SHAKTI_TEXT_MAX, "");
        slot_copy_str(mcp->library[i].prompt_tag, SHAKTI_TEXT_MAX, "");
    }
    for (i = 0U; i < SHAKTI_DESK_CAP; i++) {
        mcp->desk_ids[i] = 0U;
    }
    mcp->desk_count = 0U;
    mcp->active_page_capsule_id = 0U;

    msg_ring_init(&mcp->outward);
    msg_ring_init(&mcp->inward);

    mcp->reflection.epoch = 0ULL;
    mcp->reflection.pending_convergence = 0U;
    mcp->reflection.answered_mask_lo = 0U;
    mcp->reflection.answered_mask_hi = 0U;
    slot_copy_str(mcp->reflection.session_name, SHAKTI_TEXT_MAX, "");
    slot_copy_str(mcp->reflection.tools_used, SHAKTI_TEXT_MAX, "");
    slot_copy_str(mcp->reflection.meta_tags, SHAKTI_TEXT_MAX, "");

    mcp->impact_score = SHAKTI_IMPACT_LOW;
    mcp->attention_level = SHAKTI_ATTN_MINIMAL;
}

int shakti_mcp_set_goal(struct shakti_mcp *mcp, uint64_t key, const char *goal)
{
    if (mcp == NULL || goal == NULL) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    if (key != mcp->owner_key) {
        return SHAKTI_SLOT_ERR_KEY;
    }
    slot_copy_str(mcp->goal, SHAKTI_TEXT_MAX, goal);
    return SHAKTI_SLOT_OK;
}

int shakti_mcp_set_notebook(struct shakti_mcp *mcp, uint64_t key, const char *note)
{
    if (mcp == NULL || note == NULL) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    if (key != mcp->owner_key) {
        return SHAKTI_SLOT_ERR_KEY;
    }
    slot_copy_str(mcp->notebook, SHAKTI_NOTEBOOK_MAX, note);
    return SHAKTI_SLOT_OK;
}

int shakti_mcp_set_impact(struct shakti_mcp *mcp, uint32_t impact_score)
{
    if (mcp == NULL) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    if (impact_score > SHAKTI_IMPACT_MAX) {
        return SHAKTI_SLOT_ERR_RANGE;
    }
    mcp->impact_score = impact_score;
    if (impact_score <= SHAKTI_IMPACT_LOW) {
        mcp->attention_level = SHAKTI_ATTN_MINIMAL;
    } else if (impact_score <= SHAKTI_IMPACT_MED) {
        mcp->attention_level = SHAKTI_ATTN_BALANCED;
    } else {
        mcp->attention_level = SHAKTI_ATTN_DEEP;
    }
    return SHAKTI_SLOT_OK;
}

int shakti_mcp_push_inward(struct shakti_mcp *mcp, const char *msg)
{
    if (mcp == NULL || msg == NULL) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    return msg_ring_push(&mcp->inward, msg);
}

int shakti_mcp_pop_inward(struct shakti_mcp *mcp, uint64_t key, char *out_buf, size_t out_cap)
{
    if (mcp == NULL || out_buf == NULL || out_cap == 0U) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    if (key != mcp->owner_key) {
        return SHAKTI_SLOT_ERR_KEY;
    }
    return msg_ring_pop(&mcp->inward, out_buf, out_cap);
}

int shakti_mcp_push_outward(struct shakti_mcp *mcp, uint64_t key, const char *msg)
{
    if (mcp == NULL || msg == NULL) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    if (key != mcp->owner_key) {
        return SHAKTI_SLOT_ERR_KEY;
    }
    return msg_ring_push(&mcp->outward, msg);
}

int shakti_mcp_pop_outward(struct shakti_mcp *mcp, char *out_buf, size_t out_cap)
{
    if (mcp == NULL || out_buf == NULL || out_cap == 0U) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    return msg_ring_pop(&mcp->outward, out_buf, out_cap);
}

int shakti_mcp_stage_reflection(struct shakti_mcp *mcp,
                                uint64_t key,
                                const char *session_name,
                                const char *tools_used,
                                const char *meta_tags,
                                uint8_t mask_lo,
                                uint8_t mask_hi)
{
    if (mcp == NULL || session_name == NULL || tools_used == NULL || meta_tags == NULL) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    if (key != mcp->owner_key) {
        return SHAKTI_SLOT_ERR_KEY;
    }
    /* Require all 13 self-reflection questions answered (lo=0xFF, hi=0x1F) */
    if (mask_lo != 0xFFU || (mask_hi & 0x1FU) != 0x1FU) {
        return SHAKTI_SLOT_ERR_RANGE;
    }
    mcp->reflection.epoch = mcp->epoch;
    mcp->reflection.pending_convergence = 1U;
    mcp->reflection.answered_mask_lo = mask_lo;
    mcp->reflection.answered_mask_hi = (uint8_t)(mask_hi & 0x1FU);
    slot_copy_str(mcp->reflection.session_name, SHAKTI_TEXT_MAX, session_name);
    slot_copy_str(mcp->reflection.tools_used, SHAKTI_TEXT_MAX, tools_used);
    slot_copy_str(mcp->reflection.meta_tags, SHAKTI_TEXT_MAX, meta_tags);
    return SHAKTI_SLOT_OK;
}

int shakti_mcp_converge_reflection_to_library(struct shakti_mcp *mcp,
                                              uint64_t key,
                                              uint64_t beat_now,
                                              uint32_t *out_capsule_id)
{
    size_t i;
    if (mcp == NULL || out_capsule_id == NULL) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    if (key != mcp->owner_key) {
        return SHAKTI_SLOT_ERR_KEY;
    }
    if (mcp->reflection.pending_convergence == 0U) {
        return SHAKTI_SLOT_ERR_UNCONVERGED;
    }
    /* Store whole atomic capsule into Long-Term Library after Convergence */
    for (i = 0U; i < SHAKTI_CAPSULE_CAP; i++) {
        if (mcp->library[i].in_use == 0U) {
            uint32_t cid = (uint32_t)(i + 1U);
            mcp->library[i].id = cid;
            mcp->library[i].trained_epoch = mcp->epoch;
            mcp->library[i].in_use = 1U;
            mcp->library[i].converged = 1U;
            slot_copy_str(mcp->library[i].menu_name, SHAKTI_TEXT_MAX, mcp->reflection.session_name);
            slot_copy_str(mcp->library[i].tool_name, SHAKTI_TEXT_MAX, mcp->reflection.tools_used);
            slot_copy_str(mcp->library[i].prompt_tag, SHAKTI_TEXT_MAX, mcp->reflection.meta_tags);
            mcp->reflection.pending_convergence = 0U;
            mcp->heartbeat_count = beat_now;
            mcp->epoch++;
            *out_capsule_id = cid;
            return SHAKTI_SLOT_OK;
        }
    }
    return SHAKTI_SLOT_ERR_FULL;
}

int shakti_mcp_load_library_to_desk(struct shakti_mcp *mcp, uint64_t key, uint32_t capsule_id)
{
    size_t i;
    int found = 0;
    if (mcp == NULL) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    if (key != mcp->owner_key) {
        return SHAKTI_SLOT_ERR_KEY;
    }
    for (i = 0U; i < SHAKTI_CAPSULE_CAP; i++) {
        if (mcp->library[i].in_use != 0U &&
            mcp->library[i].converged != 0U &&
            mcp->library[i].id == capsule_id) {
            found = 1;
            break;
        }
    }
    if (!found) {
        return SHAKTI_SLOT_ERR_NOTFOUND;
    }
    for (i = 0U; i < mcp->desk_count; i++) {
        if (mcp->desk_ids[i] == capsule_id) {
            return SHAKTI_SLOT_OK; /* already on desk */
        }
    }
    if (mcp->desk_count >= SHAKTI_DESK_CAP) {
        return SHAKTI_SLOT_ERR_FULL;
    }
    mcp->desk_ids[mcp->desk_count] = capsule_id;
    mcp->desk_count++;
    return SHAKTI_SLOT_OK;
}

int shakti_mcp_focus_desk_to_page(struct shakti_mcp *mcp, uint64_t key, uint32_t capsule_id)
{
    size_t i;
    if (mcp == NULL) {
        return SHAKTI_SLOT_ERR_NULL;
    }
    if (key != mcp->owner_key) {
        return SHAKTI_SLOT_ERR_KEY;
    }
    /* Working Page may ONLY focus on a whole capsule already loaded onto the Desk */
    for (i = 0U; i < mcp->desk_count; i++) {
        if (mcp->desk_ids[i] == capsule_id) {
            mcp->active_page_capsule_id = capsule_id;
            return SHAKTI_SLOT_OK;
        }
    }
    return SHAKTI_SLOT_ERR_NOTFOUND;
}
