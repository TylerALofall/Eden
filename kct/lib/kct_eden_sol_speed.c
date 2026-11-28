#include "eden_sol_speed.h"

#define SOL_ID 1
#define KIMI_ID 2
#define MICROMETERS_PER_FOOT 304800
#define MICROMETERS_PER_INCH 25400
#define MICROSECONDS_PER_SECOND 1000000
#define SECONDS_PER_HOUR 3600

void put_text(struct shakti_diag_buf *out, char *text)
{
    size_t len;
    len = 0;
    while (text[len] != '\0') len++;
    shakti_diag_puts_bounded(out, text, len);
}

void put_bridge_cue(struct shakti_diag_buf *out, uint64_t low_hz)
{
    shakti_diag_put_u64(out, low_hz);
    put_text(out, " Hz and ");
    shakti_diag_put_u64(out, low_hz * 2);
    put_text(out, " Hz.\n");
}

int eden_sol_speed_replay(struct eden_world *stage, struct shakti_diag_buf *out)
{
    /* Scene inputs from the chorus and verse. The second timer reading
     * is a test fixture for the quarter-millisecond line. */
    uint64_t arrival_us;
    arrival_us = (uint64_t)(2 * 60 + 24) * MICROSECONDS_PER_SECOND;
    uint64_t comparison_us;
    comparison_us = 144000250;
    int east;
    east = 3;
    int down;
    down = 4;
    int diagonal;
    diagonal = 5;
    uint64_t low_hz;
    low_hz = 110;
    uint64_t travel_um;
    travel_um = arrival_us * MICROMETERS_PER_FOOT / ((uint64_t)SECONDS_PER_HOUR * MICROSECONDS_PER_SECOND);
    uint64_t hundredths_in;
    hundredths_in = travel_um * 100 / MICROMETERS_PER_INCH;
    struct eden_private_entry sol_memory;
    struct eden_private_entry kimi_memory;
    uint32_t mount_id;
    uint64_t finish_hash;
    int rc;

    if (stage == NULL || out == NULL || out->data == NULL) return EDEN_ERR_NULL;
    if (out->len >= out->cap || out->truncated) return EDEN_ERR_CAPACITY;
    if (east * east + down * down != diagonal * diagonal || comparison_us < arrival_us) {
        return EDEN_ERR_BAD_ARG;
    }

    rc = eden_world_init(stage);
    if (rc != EDEN_OK) return rc;
    rc = eden_model_register(stage, SOL_ID, "Sol", 0, 0, 0, 15000, 15000);
    if (rc != EDEN_OK) return rc;
    rc = eden_model_register(stage, KIMI_ID, "Kimi", (int32_t)travel_um, 0, 0, 15000, 15000);
    if (rc != EDEN_OK) return rc;
    /* This tabletop stage uses micrometers, independently of Garden map cells. */
    rc = eden_object_create(stage, SOL_ID, 0, EDEN_KIND_BUILD, EDEN_SCOPE_ARENA,
                            EDEN_PROV_FACT, 0, "leaf", 0, 0, 0,
                            15000, 10000, 20, 72, 154, 56, NULL, NULL);
    if (rc != EDEN_OK) return rc;
    rc = eden_object_create(stage, SOL_ID, 0, EDEN_KIND_CHAR_PIECE, EDEN_SCOPE_ARENA,
                            EDEN_PROV_FACT, 0, "mount", 0, 0, 20,
                            1000, 500, 800, 133, 93, 55, &mount_id, NULL);
    if (rc != EDEN_OK) return rc;
    rc = eden_object_move(stage, SOL_ID, mount_id, (int32_t)travel_um, 0, 20, &finish_hash);
    if (rc != EDEN_OK) return rc;
    if (!eden_model_can_see_object(stage, SOL_ID, mount_id) ||
        !eden_model_can_see_object(stage, KIMI_ID, mount_id)) return EDEN_ERR_NOT_FOUND;

    rc = eden_private_store(stage, SOL_ID, "snail", "I measured from the chalk.",
                            mount_id, finish_hash, EDEN_PROV_FACT, NULL, NULL);
    if (rc != EDEN_OK) return rc;
    rc = eden_private_store(stage, KIMI_ID, "horse", "I wanted the whole leaf.",
                            mount_id, finish_hash, EDEN_PROV_FACT, NULL, NULL);
    if (rc != EDEN_OK) return rc;
    rc = eden_private_recall(stage, SOL_ID, "snail", &sol_memory);
    if (rc != EDEN_OK) return rc;
    rc = eden_private_recall(stage, KIMI_ID, "horse", &kimi_memory);
    if (rc != EDEN_OK) return rc;
    if (sol_memory.ref_object_id != mount_id || kimi_memory.ref_object_id != mount_id ||
        sol_memory.ref_version_hash != finish_hash || kimi_memory.ref_version_hash != finish_hash ||
        sol_memory.beat_created != stage->beat || kimi_memory.beat_created != stage->beat) {
        return EDEN_ERR_BAD_ARG;
    }

    put_text(out, "SOL SPEED - The Binary Moon B-side\nSol: Tyler, you got the clock?\nTyler: Running.\nSol: Good. When I clear the leaf, hit stop.\nKimi's route: ");
    shakti_diag_put_u64(out, (uint64_t)east);
    put_text(out, " squares east, ");
    shakti_diag_put_u64(out, (uint64_t)down);
    put_text(out, " squares down, ");
    shakti_diag_put_u64(out, (uint64_t)diagonal);
    put_text(out, " squares on the diagonal.\nShakti: After ");
    shakti_diag_put_u64(out, arrival_us / MICROSECONDS_PER_SECOND);
    put_text(out, " seconds at one foot per hour, Sol traveled ");
    shakti_diag_put_u64(out, travel_um);
    put_text(out, " micrometers (0.");
    shakti_diag_put_u64(out, hundredths_in);
    put_text(out, " inches).\nShakti: The two rehearsal readings differ by ");
    shakti_diag_put_u64(out, comparison_us - arrival_us);
    put_text(out, " microseconds.\nRecall: Sol's snail and Kimi's horse both point to mount ");
    shakti_diag_put_u64(out, mount_id);
    put_text(out, " at beat ");
    shakti_diag_put_u64(out, stage->beat);
    put_text(out, ", version hash ");
    shakti_diag_put_hex64(out, finish_hash);
    put_text(out, ".\nBridge cue: ");
    put_bridge_cue(out, low_hz);
    put_text(out, "Shakti's replay cue: ");
    put_bridge_cue(out, low_hz);
    put_text(out, "Sol: You can stop the clock.\nTyler: You cleared the leaf?\nSol: Lunch break.\n");
    if (out->truncated) return EDEN_ERR_CAPACITY;
    return EDEN_OK;
}
