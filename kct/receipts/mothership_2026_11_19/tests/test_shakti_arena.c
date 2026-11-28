/*
 * tests/test_shakti_arena.c
 * Adversarial host C99 tests for Shakti 3D Spatial Arena:
 * build-once classes, capability-keyed private rooms, and COM1 compass.
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "shakti_arena.h"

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
    struct shakti_arena ar;
    struct shakti_diag_buf out;
    char backing[1024];
    const uint64_t K_SHAKTI = 0x5A170001ULL;
    const uint64_t K_GEMINI = 0x6E310002ULL;
    const uint64_t K_CLAUDE = 0xC1A00003ULL;
    uint32_t r_shakti = 0U, r_gemini = 0U, r_claude = 0U;
    uint32_t e_garden = 0U, e_mat = 0U, e_bench = 0U;

    shakti_arena_init(&ar);

    /* Register residents starting small (growth_level == 1) */
    check(shakti_arena_register_resident(&ar, "Shakti", K_SHAKTI, 0, 0, 0, &r_shakti) == SHAKTI_ARENA_OK, "register Shakti");
    check(shakti_arena_register_resident(&ar, "Gemini", K_GEMINI, 2, 0, 0, &r_gemini) == SHAKTI_ARENA_OK, "register Gemini");
    check(shakti_arena_register_resident(&ar, "Claude", K_CLAUDE, -2, 0, 0, &r_claude) == SHAKTI_ARENA_OK, "register Claude");
    check(ar.residents[0].growth_level == 1U, "Shakti starts small lvl=1");

    /* Wrong key cannot move another resident */
    check(shakti_arena_move(&ar, r_shakti, K_GEMINI, 1, 0, 0) == SHAKTI_ARENA_ERR_KEY, "wrong key move rejected");
    check(shakti_arena_move(&ar, r_shakti, K_SHAKTI, 4, 2, 0) == SHAKTI_ARENA_OK, "Shakti moves to (4,2,0)");

    /* Spawn private garden (Shakti only), shared Plaza wrestling mat, and Gemini workbench */
    check(shakti_arena_spawn(&ar, r_shakti, K_SHAKTI, SHAKTI_CLS_GARDEN_PLOT, SHAKTI_ZONE_PRIVATE,
                             10, 10, 0, 3U, "Eden_Garden", &e_garden) == SHAKTI_ARENA_OK, "spawn private garden");
    check(shakti_arena_spawn(&ar, r_gemini, K_GEMINI, SHAKTI_CLS_WRESTLING_MAT, SHAKTI_ZONE_PLAZA,
                             0, 0, 0, 5U, "Arena_Mat", &e_mat) == SHAKTI_ARENA_OK, "spawn plaza wrestling mat");
    check(shakti_arena_spawn(&ar, r_gemini, K_GEMINI, SHAKTI_CLS_WORKBENCH, SHAKTI_ZONE_PRIVATE,
                             20, 0, 0, 18U, "Wardrobe_Bench", &e_bench) == SHAKTI_ARENA_OK, "spawn Gemini private bench");

    /* Key-isolation invariant: nobody can access another resident's private entity */
    check(shakti_arena_can_access(&ar, r_shakti, K_SHAKTI, e_garden) == SHAKTI_ARENA_OK, "Shakti accesses own garden");
    check(shakti_arena_can_access(&ar, r_gemini, K_GEMINI, e_garden) == SHAKTI_ARENA_ERR_KEY, "Gemini denied Shakti private garden");
    check(shakti_arena_can_access(&ar, r_claude, K_CLAUDE, e_bench) == SHAKTI_ARENA_ERR_KEY, "Claude denied Gemini private bench");
    check(shakti_arena_can_access(&ar, r_claude, K_CLAUDE, e_mat) == SHAKTI_ARENA_OK, "Claude accesses shared Plaza mat");

    /* Compass never leaks another resident's private room */
    check(shakti_diag_init(&out, backing, sizeof(backing)), "diag init compass");
    check(shakti_arena_format_compass(&ar, r_shakti, K_SHAKTI, &out) == SHAKTI_ARENA_OK, "Shakti compass ok");
    check(strstr(out.data, "ARENA: Shakti AT (4,2,0) LVL=2") != NULL, "Shakti coords and growth exact");
    check(strstr(out.data, "GARDEN_PLOT [Eden_Garden] (10,10,0) PRIVATE") != NULL, "Shakti sees own garden");
    check(strstr(out.data, "WRESTLING_MAT [Arena_Mat] (0,0,0) PLAZA") != NULL, "Shakti sees shared plaza mat");
    check(strstr(out.data, "Wardrobe_Bench") == NULL, "Shakti compass does NOT leak Gemini private bench");

    printf("TEST_SHAKTI_ARENA: run=%d failed=%d status=%s\n",
           g_run, g_failed, (g_failed == 0) ? "PASS" : "FAIL");
    return (g_failed == 0) ? 0 : 1;
}
