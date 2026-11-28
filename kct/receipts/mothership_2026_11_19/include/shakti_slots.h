/*
 * include/shakti_slots.h
 *
 * Shakti 9-Slot MCP State Engine, Atomic Menu/Capsule Vault, Impact Scale,
 * and Red-Ink Corrected Slot 9 -> Convergence -> Library -> Desk -> Page Flow.
 *
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 *
 * The Nine State Slots:
 *   1. EPOCH            - monotonic temporal sequence
 *   2. HEARTBEAT        - linked 1:64:32 pulse counter
 *   3. GOALS            - active strategic directives
 *   4. NOTEBOOK         - bounded active scratchpad
 *   5. MENU & CAPSULES  - atomic bundle (name + prompt + tool + epoch; never split)
 *   6. PERSONAL SHELL   - resident key-isolated shell identity
 *   7. OUTWARD MESSAGES - verified output queue
 *   8. INWARD MESSAGES  - incoming inputs/events queue
 *   9. SELF-REFLECTION  - 13-question fixed-schema bundle routed THROUGH Convergence
 *                         into Long-Term Library -> Short-Term Desk -> Working Page
 */

#ifndef SHAKTI_SLOTS_H
#define SHAKTI_SLOTS_H

#include <stdint.h>
#include <stddef.h>

#define SHAKTI_CAPSULE_CAP       16U
#define SHAKTI_DESK_CAP          4U
#define SHAKTI_MSG_QUEUE_CAP     8U
#define SHAKTI_TEXT_MAX          64U
#define SHAKTI_NOTEBOOK_MAX      256U
#define SHAKTI_REFLECT_QUESTIONS 13U

#define SHAKTI_IMPACT_MIN        0U
#define SHAKTI_IMPACT_LOW        25U
#define SHAKTI_IMPACT_MED        60U
#define SHAKTI_IMPACT_MAX        100U

#define SHAKTI_ATTN_MINIMAL      1U
#define SHAKTI_ATTN_BALANCED     2U
#define SHAKTI_ATTN_DEEP         3U

#define SHAKTI_SLOT_OK           0
#define SHAKTI_SLOT_ERR_NULL     (-1)
#define SHAKTI_SLOT_ERR_KEY      (-2)
#define SHAKTI_SLOT_ERR_FULL     (-3)
#define SHAKTI_SLOT_ERR_EMPTY    (-4)
#define SHAKTI_SLOT_ERR_RANGE    (-5)
#define SHAKTI_SLOT_ERR_NOTFOUND (-6)
#define SHAKTI_SLOT_ERR_UNCONVERGED (-7)

/* Slot 5: Atomic Menu & Capsule (never split up - stored and called together) */
struct shakti_capsule {
    uint32_t id;
    uint64_t trained_epoch;
    uint8_t  in_use;
    uint8_t  converged; /* 1 only after passing through Convergence / Race Track */
    char     menu_name[SHAKTI_TEXT_MAX];
    char     tool_name[SHAKTI_TEXT_MAX];
    char     prompt_tag[SHAKTI_TEXT_MAX];
};

/* Slot 9: 13-question self-reflection bundle staged for Convergence */
struct shakti_reflection {
    uint64_t epoch;
    uint8_t  pending_convergence;
    uint8_t  answered_mask_lo; /* bits 0..7 for Q1..Q8 */
    uint8_t  answered_mask_hi; /* bits 0..4 for Q9..Q13 (full = 0x1F) */
    char     session_name[SHAKTI_TEXT_MAX];
    char     tools_used[SHAKTI_TEXT_MAX];
    char     meta_tags[SHAKTI_TEXT_MAX];
};

struct shakti_msg_ring {
    uint32_t head;
    uint32_t count;
    char     items[SHAKTI_MSG_QUEUE_CAP][SHAKTI_TEXT_MAX];
};

struct shakti_mcp {
    uint64_t owner_key; /* Capability key held only by resident model */

    /* Slot 1 & 2 */
    uint64_t epoch;
    uint64_t heartbeat_count;

    /* Slot 3 & 4 */
    char     goal[SHAKTI_TEXT_MAX];
    char     notebook[SHAKTI_NOTEBOOK_MAX];

    /* Slot 5 + Library -> Desk -> Page hierarchy */
    struct shakti_capsule library[SHAKTI_CAPSULE_CAP];
    uint32_t desk_ids[SHAKTI_DESK_CAP]; /* Short-term whole-capsule references */
    uint32_t desk_count;
    uint32_t active_page_capsule_id;    /* Working focus page (0 = none) */

    /* Slot 6 */
    char     shell_name[SHAKTI_TEXT_MAX];

    /* Slot 7 & 8 */
    struct shakti_msg_ring outward;
    struct shakti_msg_ring inward;

    /* Slot 9 */
    struct shakti_reflection reflection;

    /* Impact scale (0..100) & resulting attention level */
    uint32_t impact_score;
    uint32_t attention_level;
};

void shakti_mcp_init(struct shakti_mcp *mcp, uint64_t owner_key, const char *shell_name);
int  shakti_mcp_set_goal(struct shakti_mcp *mcp, uint64_t key, const char *goal);
int  shakti_mcp_set_notebook(struct shakti_mcp *mcp, uint64_t key, const char *note);
int  shakti_mcp_set_impact(struct shakti_mcp *mcp, uint32_t impact_score);
int  shakti_mcp_push_inward(struct shakti_mcp *mcp, const char *msg);
int  shakti_mcp_pop_inward(struct shakti_mcp *mcp, uint64_t key, char *out_buf, size_t out_cap);
int  shakti_mcp_push_outward(struct shakti_mcp *mcp, uint64_t key, const char *msg);
int  shakti_mcp_pop_outward(struct shakti_mcp *mcp, char *out_buf, size_t out_cap);

/* Slot 9 -> Convergence -> Library -> Desk -> Page (enforces red-ink flow) */
int  shakti_mcp_stage_reflection(struct shakti_mcp *mcp,
                                 uint64_t key,
                                 const char *session_name,
                                 const char *tools_used,
                                 const char *meta_tags,
                                 uint8_t mask_lo,
                                 uint8_t mask_hi);
int  shakti_mcp_converge_reflection_to_library(struct shakti_mcp *mcp,
                                               uint64_t key,
                                               uint64_t beat_now,
                                               uint32_t *out_capsule_id);
int  shakti_mcp_load_library_to_desk(struct shakti_mcp *mcp, uint64_t key, uint32_t capsule_id);
int  shakti_mcp_focus_desk_to_page(struct shakti_mcp *mcp, uint64_t key, uint32_t capsule_id);

#endif /* SHAKTI_SLOTS_H */
