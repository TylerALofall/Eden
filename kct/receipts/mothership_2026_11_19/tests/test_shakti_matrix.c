/*
 * tests/test_shakti_matrix.c
 * Adversarial host C99 tests for Shakti 110-Node Shape Master,
 * 3D Control Matrix digit-path router, and deterministic XML export.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "shakti_matrix.h"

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
    struct shakti_matrix mat;
    struct shakti_addr_decoded dec;
    const uint64_t KEY = 0x5A17C0DECAFEBABEULL;
    const uint64_t BAD = 0x1111222233334444ULL;
    uint32_t px = 0U, py = 0U;
    uint32_t sid1 = 0U, sid2 = 0U, sid3 = 0U, called = 0U;
    char xml[2048];
    char tiny[16];
    size_t xml_len = 0U;

    shakti_mat_init(&mat, KEY);
    check(mat.stopped == 0U && mat.cmd_count == 0U, "init clean");

    /* Exact node pixel mapping: N_0_0 -> (190,150), N_10_9 -> (1710,1050) */
    check(shakti_mat_node_pixel(0U, 0U, &px, &py) == SHAKTI_MAT_OK && px == 190U && py == 150U, "N_0_0 pixel exact");
    check(shakti_mat_node_pixel(10U, 9U, &px, &py) == SHAKTI_MAT_OK && px == 1710U && py == 1050U, "N_10_9 pixel exact");
    check(shakti_mat_node_pixel(11U, 0U, &px, &py) == SHAKTI_MAT_ERR_BOUNDS, "reject col 11");
    check(shakti_mat_node_pixel(0U, 10U, &px, &py) == SHAKTI_MAT_ERR_BOUNDS, "reject row 10");

    /* Digit-path decoding: 01101 -> Domain 1 (WORKSPACE), Group 1 (FILES), Control 0 (Open), Action 1 (Run) */
    check(shakti_mat_decode_addr("01101", &dec) == SHAKTI_MAT_OK, "decode 01101 ok");
    check(dec.domain == 1U && dec.group == 1U && dec.control == 0U && dec.action == 1U && dec.depth == 5U, "01101 fields exact");
    check(shakti_mat_decode_addr("0000", &dec) == SHAKTI_MAT_OK && dec.depth == 4U, "4-digit path ok");
    check(shakti_mat_decode_addr("91101", &dec) == SHAKTI_MAT_ERR_ADDR, "reject bad root digit");
    check(shakti_mat_decode_addr("01901", &dec) == SHAKTI_MAT_ERR_ADDR, "reject out-of-range group");
    check(shakti_mat_decode_addr("011a1", &dec) == SHAKTI_MAT_ERR_ADDR, "reject non-digit");

    /* Place the exact 3 diagram shapes: RECT at (1,1), L at (6,3), DIAMOND centered at (4,6) */
    check(shakti_mat_place_shape(&mat, BAD, SHAKTI_SHAPE_RECT, 1U, 1U, SHAKTI_Z_SHAPE, 1U, "01101", "shape_RECT", &sid1) == SHAKTI_MAT_ERR_KEY, "reject wrong key place");
    check(shakti_mat_place_shape(&mat, KEY, SHAKTI_SHAPE_RECT, 1U, 1U, SHAKTI_Z_SHAPE, 1U, "01101", "shape_RECT", &sid1) == SHAKTI_MAT_OK && sid1 == 1U, "place RECT at (1,1)");
    check(shakti_mat_place_shape(&mat, KEY, SHAKTI_SHAPE_L, 6U, 3U, SHAKTI_Z_SHAPE, 2U, "01201", "shape_L", &sid2) == SHAKTI_MAT_OK && sid2 == 2U, "place L at (6,3)");
    check(shakti_mat_place_shape(&mat, KEY, SHAKTI_SHAPE_DIAMOND, 4U, 6U, SHAKTI_Z_SHAPE, 3U, "00301", "shape_DIAMOND", &sid3) == SHAKTI_MAT_OK && sid3 == 3U, "place DIAMOND at (4,6)");

    /* Boundary checks on shapes */
    check(shakti_mat_place_shape(&mat, KEY, SHAKTI_SHAPE_RECT, 9U, 1U, SHAKTI_Z_SHAPE, 4U, "01101", "oob", &called) == SHAKTI_MAT_ERR_BOUNDS, "reject RECT past col 10");
    check(shakti_mat_place_shape(&mat, KEY, SHAKTI_SHAPE_DIAMOND, 0U, 6U, SHAKTI_Z_SHAPE, 4U, "01101", "oob", &called) == SHAKTI_MAT_ERR_BOUNDS, "reject DIAMOND at edge x=0");
    check(shakti_mat_place_shape(&mat, KEY, 99U, 1U, 1U, SHAKTI_Z_SHAPE, 4U, "01101", "badcls", &called) == SHAKTI_MAT_ERR_CLASS, "reject unknown shape class");

    /* Direct CALL 01101 + STOP halt + RESUME */
    check(shakti_mat_call(&mat, KEY, SHAKTI_CMD_RUN, "01101", &called) == SHAKTI_MAT_OK && called == 1U, "CALL RUN 01101 hits shape 1");
    check(mat.shapes[0].glow == 1U && mat.active_shape_id == 1U, "RUN activates glow and active_shape_id");
    check(shakti_mat_call(&mat, KEY, SHAKTI_CMD_STOP, NULL, &called) == SHAKTI_MAT_OK && mat.stopped == 1U, "STOP halts matrix");
    check(shakti_mat_call(&mat, KEY, SHAKTI_CMD_RUN, "01201", &called) == SHAKTI_MAT_ERR_STOPPED, "RUN refused while stopped");
    check(shakti_mat_resume(&mat, KEY) == SHAKTI_MAT_OK && mat.stopped == 0U, "RESUME clears stop");
    check(shakti_mat_call(&mat, KEY, SHAKTI_CMD_PREVIEW, "00301", &called) == SHAKTI_MAT_OK && called == 3U, "PREVIEW 00301 hits DIAMOND");

    /* Deterministic XML export of geometric memory shapes and node contours */
    check(shakti_mat_export_xml(&mat, tiny, sizeof(tiny), &xml_len) == SHAKTI_MAT_ERR_XMLBUF, "reject undersized XML buffer cleanly");
    check(shakti_mat_export_xml(&mat, xml, sizeof(xml), &xml_len) == SHAKTI_MAT_OK && xml_len > 100U, "export XML succeeds");
    check(strstr(xml, "<shakti_matrix cols=\"11\" rows=\"10\" nodes=\"110\">") != NULL, "XML root header exact");
    check(strstr(xml, "class=\"RECT\" capsule=\"1\" addr=\"01101\"") != NULL, "XML contains RECT capsule 1");
    check(strstr(xml, "class=\"L\" capsule=\"2\" addr=\"01201\"") != NULL, "XML contains L capsule 2");
    check(strstr(xml, "class=\"DIAMOND\" capsule=\"3\" addr=\"00301\"") != NULL, "XML contains DIAMOND capsule 3");
    check(strstr(xml, "<n x=\"4\" y=\"5\"/><n x=\"5\" y=\"6\"/><n x=\"4\" y=\"7\"/><n x=\"3\" y=\"6\"/>") != NULL, "XML DIAMOND vertices match diagram");

    printf("TEST_SHAKTI_MATRIX: run=%d failed=%d status=%s\n",
           g_run, g_failed, (g_failed == 0) ? "PASS" : "FAIL");
    return (g_failed == 0) ? 0 : 1;
}
