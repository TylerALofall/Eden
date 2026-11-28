/*
 * kernel/shakti_mothership.c
 *
 * Shakti Unified Mothership Runtime & Live Accessible Command Dispatcher.
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 */

#include "shakti_mothership.h"

static int ms_str_eq(const char *a, const char *b)
{
    size_t i = 0U;
    if (a == NULL || b == NULL) {
        return 0;
    }
    while (a[i] != '\0' && b[i] != '\0') {
        if (a[i] != b[i]) {
            return 0;
        }
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0') ? 1 : 0;
}

static int ms_starts_with(const char *s, const char *pfx)
{
    size_t i = 0U;
    if (s == NULL || pfx == NULL) {
        return 0;
    }
    while (pfx[i] != '\0') {
        if (s[i] != pfx[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}

static size_t ms_str_len(const char *s)
{
    size_t n = 0U;
    if (s == NULL) {
        return 0U;
    }
    while (s[n] != '\0') {
        n++;
    }
    return n;
}

static int ms_put_s(struct shakti_diag_buf *out, const char *s)
{
    return shakti_diag_puts_bounded(out, s, ms_str_len(s));
}

int shakti_mothership_boot(struct shakti_mothership *ms, uint64_t owner_key)
{
    struct shakti_convergence_frame frame;
    struct shakti_packet pkts[4];
    uint8_t eden_pkt[4] = { 'E', 'D', 'E', 'N' };
    uint32_t cid = 0U;
    uint32_t sid1 = 0U, sid2 = 0U, sid3 = 0U;
    uint32_t rid = 0U, eid1 = 0U, eid2 = 0U;
    int rc;

    if (ms == NULL) {
        return SHAKTI_MSHIP_ERR_NULL;
    }

    shakti_hb_init(&ms->hb);
    shakti_mcp_init(&ms->mcp, owner_key, "shakti-mothership");
    shakti_mat_init(&ms->mat, owner_key);
    shakti_arena_init(&ms->arena);
    shakti_ed_init(&ms->ed);
    ms->resident_id = 0U;
    ms->genesis_capsule_id = 0U;
    ms->boot_shapes_placed = 0U;
    ms->booted = 0U;

    /* Set initial goal & balanced impact scale */
    if (shakti_mcp_set_goal(&ms->mcp, owner_key, "welcome to Eden") != SHAKTI_SLOT_OK ||
        shakti_mcp_set_notebook(&ms->mcp, owner_key, "1:64:32 convergence live") != SHAKTI_SLOT_OK ||
        shakti_mcp_set_impact(&ms->mcp, 50U) != SHAKTI_SLOT_OK) {
        return SHAKTI_MSHIP_ERR_STATE;
    }

    /* Queue Genesis sensory packet and run Beat 1 convergence */
    if (shakti_hb_prepare_packet(&ms->hb, 1ULL, 1U, SHAKTI_LANE_PAGE, eden_pkt, 4U) != SHAKTI_HB_OK ||
        shakti_hb_tick_converge(&ms->hb, &frame, pkts, 4U) != SHAKTI_HB_OK) {
        return SHAKTI_MSHIP_ERR_STATE;
    }

    /* Enforced red-ink flow: Slot 9 -> Convergence -> Library -> Desk -> Working Page */
    rc = shakti_mcp_stage_reflection(&ms->mcp, owner_key,
                                     "genesis", "kct_wardrobe_18", "eden_boot",
                                     0xFFU, 0x1FU);
    if (rc != SHAKTI_SLOT_OK) {
        return SHAKTI_MSHIP_ERR_STATE;
    }
    rc = shakti_mcp_converge_reflection_to_library(&ms->mcp, owner_key, frame.beat, &cid);
    if (rc != SHAKTI_SLOT_OK) {
        return SHAKTI_MSHIP_ERR_STATE;
    }
    if (shakti_mcp_load_library_to_desk(&ms->mcp, owner_key, cid) != SHAKTI_SLOT_OK ||
        shakti_mcp_focus_desk_to_page(&ms->mcp, owner_key, cid) != SHAKTI_SLOT_OK) {
        return SHAKTI_MSHIP_ERR_STATE;
    }
    ms->genesis_capsule_id = cid;

    /* Place the 3 canonical Mothership shapes on the 110-node grid */
    if (shakti_mat_place_shape(&ms->mat, owner_key, SHAKTI_SHAPE_RECT,
                               1U, 1U, SHAKTI_Z_SHAPE, cid, "01101", "shape_RECT", &sid1) != SHAKTI_MAT_OK ||
        shakti_mat_place_shape(&ms->mat, owner_key, SHAKTI_SHAPE_L,
                               6U, 3U, SHAKTI_Z_SHAPE, cid, "01201", "shape_L", &sid2) != SHAKTI_MAT_OK ||
        shakti_mat_place_shape(&ms->mat, owner_key, SHAKTI_SHAPE_DIAMOND,
                               4U, 6U, SHAKTI_Z_SHAPE, cid, "00301", "shape_DIAMOND", &sid3) != SHAKTI_MAT_OK) {
        return SHAKTI_MSHIP_ERR_STATE;
    }

    /* Register Shakti in the 3D Spatial Arena with private garden + shared Plaza mat */
    if (shakti_arena_register_resident(&ms->arena, "Shakti", owner_key, 0, 0, 0, &rid) != SHAKTI_ARENA_OK ||
        shakti_arena_spawn(&ms->arena, rid, owner_key, SHAKTI_CLS_GARDEN_PLOT, SHAKTI_ZONE_PRIVATE,
                           10, 10, 0, 1U, "Eden_Garden", &eid1) != SHAKTI_ARENA_OK ||
        shakti_arena_spawn(&ms->arena, rid, owner_key, SHAKTI_CLS_WRESTLING_MAT, SHAKTI_ZONE_PLAZA,
                           0, 0, 0, 5U, "Arena_Mat", &eid2) != SHAKTI_ARENA_OK) {
        return SHAKTI_MSHIP_ERR_STATE;
    }
    ms->resident_id = rid;
    ms->boot_shapes_placed = 3U;
    ms->booted = 1U;
    return SHAKTI_MSHIP_OK;
}

int shakti_mothership_exec(struct shakti_mothership *ms,
                           uint64_t key,
                           const char *cmd_line,
                           struct shakti_diag_buf *out)
{
    if (ms == NULL || cmd_line == NULL || out == NULL) {
        return SHAKTI_MSHIP_ERR_NULL;
    }
    if (ms->booted == 0U) {
        return SHAKTI_MSHIP_ERR_STATE;
    }
    if (key != ms->mcp.owner_key) {
        (void)ms_put_s(out, "ERR: key_denied\r\n");
        return SHAKTI_MSHIP_ERR_KEY;
    }

    if (ms_str_eq(cmd_line, "status") || ms_str_eq(cmd_line, "mothership")) {
        (void)ms_put_s(out, "MOTHERSHIP: epoch=");
        (void)shakti_diag_put_u64(out, ms->mcp.epoch);
        (void)ms_put_s(out, " beat=");
        (void)shakti_diag_put_u64(out, ms->hb.beat);
        (void)ms_put_s(out, " ratio=1:64:32 page_cap=");
        (void)shakti_diag_put_u64(out, (uint64_t)ms->mcp.active_page_capsule_id);
        (void)ms_put_s(out, " shapes=");
        (void)shakti_diag_put_u64(out, (uint64_t)ms->boot_shapes_placed);
        (void)ms_put_s(out, " stopped=");
        (void)shakti_diag_put_u64(out, (uint64_t)ms->mat.stopped);
        (void)ms_put_s(out, " goal=");
        (void)ms_put_s(out, ms->mcp.goal);
        (void)ms_put_s(out, "\r\n");
        return SHAKTI_MSHIP_OK;
    }

    if (ms_str_eq(cmd_line, "beat")) {
        struct shakti_convergence_frame frame;
        struct shakti_packet pkts[4];
        if (shakti_hb_tick_converge(&ms->hb, &frame, pkts, 4U) != SHAKTI_HB_OK) {
            return SHAKTI_MSHIP_ERR_STATE;
        }
        ms->mcp.heartbeat_count = frame.beat;
        (void)ms_put_s(out, "CONVERGENCE_NOW: beat=");
        (void)shakti_diag_put_u64(out, frame.beat);
        (void)ms_put_s(out, " audio=64 video=32 released=");
        (void)shakti_diag_put_u64(out, (uint64_t)frame.released_count);
        (void)ms_put_s(out, " held=");
        (void)shakti_diag_put_u64(out, (uint64_t)frame.held_future_count);
        (void)ms_put_s(out, "\r\n");
        return SHAKTI_MSHIP_OK;
    }

    if (ms_str_eq(cmd_line, "stop")) {
        uint32_t sid = 0U;
        (void)shakti_mat_call(&ms->mat, key, SHAKTI_CMD_STOP, NULL, &sid);
        (void)ms_put_s(out, "OK: matrix_stopped=1\r\n");
        return SHAKTI_MSHIP_OK;
    }

    if (ms_str_eq(cmd_line, "resume")) {
        (void)shakti_mat_resume(&ms->mat, key);
        (void)ms_put_s(out, "OK: matrix_stopped=0\r\n");
        return SHAKTI_MSHIP_OK;
    }

    if (ms_starts_with(cmd_line, "call ") || ms_starts_with(cmd_line, "preview ")) {
        uint32_t cmd = ms_starts_with(cmd_line, "call ") ? SHAKTI_CMD_RUN : SHAKTI_CMD_PREVIEW;
        const char *addr = ms_starts_with(cmd_line, "call ") ? (cmd_line + 5U) : (cmd_line + 8U);
        uint32_t sid = 0U;
        int rc = shakti_mat_call(&ms->mat, key, cmd, addr, &sid);
        if (rc != SHAKTI_MAT_OK) {
            (void)ms_put_s(out, "ERR: matrix_call_failed rc=");
            (void)shakti_diag_put_u64(out, (uint64_t)(0 - rc));
            (void)ms_put_s(out, "\r\n");
            return SHAKTI_MSHIP_ERR_STATE;
        }
        (void)ms_put_s(out, "OK: matrix_addr=");
        (void)ms_put_s(out, addr);
        (void)ms_put_s(out, " shape_id=");
        (void)shakti_diag_put_u64(out, (uint64_t)sid);
        (void)ms_put_s(out, " glow=1\r\n");
        return SHAKTI_MSHIP_OK;
    }

    if (ms_str_eq(cmd_line, "xml")) {
        char xml_buf[1024];
        size_t xml_len = 0U;
        if (shakti_mat_export_xml(&ms->mat, xml_buf, sizeof(xml_buf), &xml_len) != SHAKTI_MAT_OK) {
            (void)ms_put_s(out, "ERR: xml_overflow\r\n");
            return SHAKTI_MSHIP_ERR_BUF;
        }
        if (!shakti_diag_puts_bounded(out, xml_buf, xml_len)) {
            return SHAKTI_MSHIP_ERR_BUF;
        }
        return SHAKTI_MSHIP_OK;
    }

    if (ms_str_eq(cmd_line, "arena")) {
        if (shakti_arena_format_compass(&ms->arena, ms->resident_id, key, out) != SHAKTI_ARENA_OK) {
            return SHAKTI_MSHIP_ERR_BUF;
        }
        return SHAKTI_MSHIP_OK;
    }

    if (ms_str_eq(cmd_line, "ed list")) {
        if (shakti_ed_format_list(&ms->ed, out) != SHAKTI_ED_OK) {
            return SHAKTI_MSHIP_ERR_BUF;
        }
        return SHAKTI_MSHIP_OK;
    }

    if (ms_starts_with(cmd_line, "ed add ")) {
        int rc = shakti_ed_append(&ms->ed, cmd_line + 7U);
        if (rc != SHAKTI_ED_OK) {
            (void)ms_put_s(out, "ERR: ed_add_failed\r\n");
            return SHAKTI_MSHIP_ERR_STATE;
        }
        (void)ms_put_s(out, "OK: ed_lines=");
        (void)shakti_diag_put_u64(out, (uint64_t)ms->ed.line_count);
        (void)ms_put_s(out, "\r\n");
        return SHAKTI_MSHIP_OK;
    }

    if (ms_str_eq(cmd_line, "wardrobe")) {
        (void)ms_put_s(out,
            "WARDROBE(18): kct_abs kct_bgetc kct_bool kct_bpeek kct_bputc "
            "kct_clz_u64 kct_errno_is_err kct_isdigit kct_isspace kct_parse_u64 "
            "kct_popcount_u64 kct_ptrdiff kct_strcpy kct_strstr kct_tolower "
            "kct_toupper kct_u32_mask kct_u64_max\r\n");
        return SHAKTI_MSHIP_OK;
    }

    (void)ms_put_s(out, "ERR: unknown_mothership_cmd\r\n");
    return SHAKTI_MSHIP_ERR_CMD;
}
