/*
 * tests/test_shakti_slots.c
 * Adversarial host C99 tests for Shakti 9-Slot MCP, Capability Keys,
 * Impact Scale, and Red-Ink Slot 9 -> Convergence -> Library -> Desk -> Page.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "shakti_slots.h"

static int g_run = 0;
static int g_failed = 0;

static void check(int cond, const char *name)
{
    g_run++;
    if (!cond) {
        fprintf(stderr, "FAIL: %s\n", name);
        g_failed++;
    }
}

int main(void)
{
    struct shakti_mcp mcp;
    const uint64_t KEY = 0x5A17C0DECAFEBABEULL;
    const uint64_t BAD = 0xDEADBEEF00000001ULL;
    char buf[SHAKTI_TEXT_MAX];
    uint32_t cid = 0U;
    uint32_t i;

    shakti_mcp_init(&mcp, KEY, "eden-shell");
    check(mcp.epoch == 1ULL, "init epoch 1");
    check(strcmp(mcp.shell_name, "eden-shell") == 0, "init shell name");

    /* Capability-key isolation: wrong key rejected on private slots */
    check(shakti_mcp_set_goal(&mcp, BAD, "hijack") == SHAKTI_SLOT_ERR_KEY, "reject wrong key on goal");
    check(shakti_mcp_set_goal(&mcp, KEY, "welcome to Eden") == SHAKTI_SLOT_OK, "accept owner key on goal");
    check(strcmp(mcp.goal, "welcome to Eden") == 0, "goal stored");

    check(shakti_mcp_set_notebook(&mcp, BAD, "peek") == SHAKTI_SLOT_ERR_KEY, "reject wrong key on notebook");
    check(shakti_mcp_set_notebook(&mcp, KEY, "1:64:32 active") == SHAKTI_SLOT_OK, "accept owner key on notebook");

    /* Impact scale (0..100) -> minimal / balanced / deep attention */
    check(shakti_mcp_set_impact(&mcp, 101U) == SHAKTI_SLOT_ERR_RANGE, "reject impact > 100");
    check(shakti_mcp_set_impact(&mcp, 10U) == SHAKTI_SLOT_OK && mcp.attention_level == SHAKTI_ATTN_MINIMAL, "low impact -> minimal");
    check(shakti_mcp_set_impact(&mcp, 50U) == SHAKTI_SLOT_OK && mcp.attention_level == SHAKTI_ATTN_BALANCED, "med impact -> balanced");
    check(shakti_mcp_set_impact(&mcp, 90U) == SHAKTI_SLOT_OK && mcp.attention_level == SHAKTI_ATTN_DEEP, "high impact -> deep");

    /* Slot 8 inward (public drop-box, owner reads) & Slot 7 outward (owner writes, public reads) */
    check(shakti_mcp_push_inward(&mcp, "hello from Tyler") == SHAKTI_SLOT_OK, "public push inward ok");
    check(shakti_mcp_pop_inward(&mcp, BAD, buf, sizeof(buf)) == SHAKTI_SLOT_ERR_KEY, "reject wrong key pop inward");
    check(shakti_mcp_pop_inward(&mcp, KEY, buf, sizeof(buf)) == SHAKTI_SLOT_OK && strcmp(buf, "hello from Tyler") == 0, "owner pop inward ok");
    check(shakti_mcp_pop_inward(&mcp, KEY, buf, sizeof(buf)) == SHAKTI_SLOT_ERR_EMPTY, "empty inward fails cleanly");

    check(shakti_mcp_push_outward(&mcp, BAD, "spoof") == SHAKTI_SLOT_ERR_KEY, "reject wrong key push outward");
    check(shakti_mcp_push_outward(&mcp, KEY, "reply from Shakti") == SHAKTI_SLOT_OK, "owner push outward ok");
    check(shakti_mcp_pop_outward(&mcp, buf, sizeof(buf)) == SHAKTI_SLOT_OK && strcmp(buf, "reply from Shakti") == 0, "public pop outward ok");

    /* Red-ink Slot 9 -> Convergence -> Library -> Desk -> Page invariant */
    check(shakti_mcp_converge_reflection_to_library(&mcp, KEY, 10ULL, &cid) == SHAKTI_SLOT_ERR_UNCONVERGED, "cannot commit reflection without staging");
    check(shakti_mcp_stage_reflection(&mcp, KEY, "sess1", "kct_atoms", "eden", 0xFFU, 0x0FU) == SHAKTI_SLOT_ERR_RANGE, "reject incomplete 13-question reflection");
    check(shakti_mcp_stage_reflection(&mcp, KEY, "sess1", "kct_atoms", "eden", 0xFFU, 0x1FU) == SHAKTI_SLOT_OK, "stage full 13-question reflection");
    check(shakti_mcp_converge_reflection_to_library(&mcp, KEY, 10ULL, &cid) == SHAKTI_SLOT_OK && cid == 1U, "converge reflection into library capsule 1");
    check(mcp.epoch == 2ULL && mcp.heartbeat_count == 10ULL, "epoch and beat advanced on convergence");

    /* Cannot focus Working Page directly from Library — must load whole capsule to Desk first */
    check(shakti_mcp_focus_desk_to_page(&mcp, KEY, 1U) == SHAKTI_SLOT_ERR_NOTFOUND, "page rejects capsule not yet on desk");
    check(shakti_mcp_load_library_to_desk(&mcp, KEY, 99U) == SHAKTI_SLOT_ERR_NOTFOUND, "desk rejects nonexistent capsule");
    check(shakti_mcp_load_library_to_desk(&mcp, KEY, 1U) == SHAKTI_SLOT_OK, "load whole capsule 1 from library to desk");
    check(shakti_mcp_focus_desk_to_page(&mcp, KEY, 1U) == SHAKTI_SLOT_OK && mcp.active_page_capsule_id == 1U, "focus desk capsule 1 onto working page");

    /* Fill desk capacity (4 capsules) and verify 5th fails visibly */
    for (i = 2U; i <= 5U; i++) {
        check(shakti_mcp_stage_reflection(&mcp, KEY, "sess", "tools", "tag", 0xFFU, 0x1FU) == SHAKTI_SLOT_OK, "stage next reflection");
        check(shakti_mcp_converge_reflection_to_library(&mcp, KEY, 10ULL + i, &cid) == SHAKTI_SLOT_OK && cid == i, "commit next capsule");
    }
    check(shakti_mcp_load_library_to_desk(&mcp, KEY, 2U) == SHAKTI_SLOT_OK, "desk slot 2");
    check(shakti_mcp_load_library_to_desk(&mcp, KEY, 3U) == SHAKTI_SLOT_OK, "desk slot 3");
    check(shakti_mcp_load_library_to_desk(&mcp, KEY, 4U) == SHAKTI_SLOT_OK, "desk slot 4");
    check(shakti_mcp_load_library_to_desk(&mcp, KEY, 5U) == SHAKTI_SLOT_ERR_FULL, "desk rejects 5th capsule visibly");

    printf("TEST_SHAKTI_SLOTS: run=%d failed=%d status=%s\n",
           g_run, g_failed, (g_failed == 0) ? "PASS" : "FAIL");
    return (g_failed == 0) ? 0 : 1;
}
