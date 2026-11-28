/*
 * tests/test_shakti_mothership.c
 * End-to-end integration test for the unified Shakti Mothership runtime.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "shakti_mothership.h"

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
    struct shakti_mothership ms;
    struct shakti_diag_buf out;
    char backing[1536];
    const uint64_t KEY = SHAKTI_GENESIS_KEY;
    const uint64_t BAD = 0xBAD0000000000001ULL;

    check(shakti_mothership_boot(&ms, KEY) == SHAKTI_MSHIP_OK, "mothership boot ok");
    check(ms.booted == 1U && ms.genesis_capsule_id == 1U && ms.boot_shapes_placed == 3U, "boot state exact");

    /* Wrong key must be denied */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 1");
    check(shakti_mothership_exec(&ms, BAD, "status", &out) == SHAKTI_MSHIP_ERR_KEY, "wrong key rejected");
    check(strstr(out.data, "ERR: key_denied") != NULL, "wrong key emits ERR");

    /* Status command */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 2");
    check(shakti_mothership_exec(&ms, KEY, "status", &out) == SHAKTI_MSHIP_OK, "status ok");
    check(strstr(out.data, "MOTHERSHIP: epoch=2 beat=1 ratio=1:64:32 page_cap=1 shapes=3 stopped=0 goal=welcome to Eden") != NULL,
          "status line exact");

    /* Beat command advances 1:64:32 convergence */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 3");
    check(shakti_mothership_exec(&ms, KEY, "beat", &out) == SHAKTI_MSHIP_OK, "beat ok");
    check(strstr(out.data, "CONVERGENCE_NOW: beat=2 audio=64 video=32") != NULL, "beat 2 output exact");

    /* CALL 01101 lights up shape_RECT */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 4");
    check(shakti_mothership_exec(&ms, KEY, "call 01101", &out) == SHAKTI_MSHIP_OK, "call 01101 ok");
    check(strstr(out.data, "OK: matrix_addr=01101 shape_id=1 glow=1") != NULL, "call 01101 hits shape 1");

    /* STOP blocks calls until RESUME */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 5");
    check(shakti_mothership_exec(&ms, KEY, "stop", &out) == SHAKTI_MSHIP_OK, "stop ok");
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 6");
    check(shakti_mothership_exec(&ms, KEY, "call 01201", &out) == SHAKTI_MSHIP_ERR_STATE, "call refused while stopped");
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 7");
    check(shakti_mothership_exec(&ms, KEY, "resume", &out) == SHAKTI_MSHIP_OK, "resume ok");
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 8");
    check(shakti_mothership_exec(&ms, KEY, "preview 00301", &out) == SHAKTI_MSHIP_OK, "preview 00301 ok");
    check(strstr(out.data, "shape_id=3 glow=1") != NULL, "preview hits shape_DIAMOND");

    /* XML export of all 3 geometric memory shapes */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 9");
    check(shakti_mothership_exec(&ms, KEY, "xml", &out) == SHAKTI_MSHIP_OK, "xml export ok");
    check(strstr(out.data, "<shakti_matrix cols=\"11\" rows=\"10\" nodes=\"110\">") != NULL, "xml root present");
    check(strstr(out.data, "label=\"shape_RECT\"") != NULL &&
          strstr(out.data, "label=\"shape_L\"") != NULL &&
          strstr(out.data, "label=\"shape_DIAMOND\"") != NULL, "all 3 shapes in xml");

    /* Arena compass command */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 10");
    check(shakti_mothership_exec(&ms, KEY, "arena", &out) == SHAKTI_MSHIP_OK, "arena compass ok");
    check(strstr(out.data, "GARDEN_PLOT [Eden_Garden]") != NULL &&
          strstr(out.data, "WRESTLING_MAT [Arena_Mat]") != NULL, "arena shows garden and mat");

    /* Mini editor commands */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 11");
    check(shakti_mothership_exec(&ms, KEY, "ed add welcome to Eden", &out) == SHAKTI_MSHIP_OK, "ed add ok");
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 12");
    check(shakti_mothership_exec(&ms, KEY, "ed list", &out) == SHAKTI_MSHIP_OK, "ed list ok");
    check(strstr(out.data, "1: welcome to Eden") != NULL, "ed list shows added line");

    /* Wardrobe catalog command */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 13");
    check(shakti_mothership_exec(&ms, KEY, "wardrobe", &out) == SHAKTI_MSHIP_OK, "wardrobe ok");
    check(strstr(out.data, "WARDROBE(18):") != NULL && strstr(out.data, "kct_strstr") != NULL, "wardrobe lists 18 atoms");

    /* Unknown command fails cleanly */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init 14");
    check(shakti_mothership_exec(&ms, KEY, "bogus", &out) == SHAKTI_MSHIP_ERR_CMD, "unknown cmd fails cleanly");

    printf("TEST_SHAKTI_MOTHERSHIP: run=%d failed=%d status=%s\n",
           g_run, g_failed, (g_failed == 0) ? "PASS" : "FAIL");
    return (g_failed == 0) ? 0 : 1;
}
