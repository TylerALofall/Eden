#ifndef EDEN_WORLD_H
#define EDEN_WORLD_H

#include <stddef.h>
#include <stdint.h>
#include "diag_fmt.h"

/*
 * Eden 3-Layer Deterministic World Engine (Freestanding ISO C99, Zero-Heap, Zero-Float).
 *
 * Nested spatial model:
 *   (Arena (Personal Space [moving integer circle] (Model Private Space [owner-only])))
 *
 * - Layer 1 (Arena): Shared integer-grid world holding persistent objects (houses,
 *   apartments, files, lore, piece-by-piece character parts). Every object keeps a
 *   permanent object_id plus a chained version hash (Astra Sharpening 1).
 * - Layer 2 (Personal Space): Moving integer circle centered on each model (sight_radius,
 *   hear_radius). Visibility and overlap use pure 64-bit integer squared-distance math.
 *   Seeing is strictly read-only.
 * - Layer 3 (Model Private Space): Owner-only private memory inside the model's circle.
 *   Any read from caller_id != owner_id is unconditionally refused (EDEN_ERR_PRIVATE_DENIED).
 * - Amendment 1 / Astra Sharpening 3: FACT blocks may never chain off ESTIMATE blocks.
 */

#define EDEN_MAX_MODELS   8
#define EDEN_MAX_OBJECTS  64
#define EDEN_MAX_PRIVATE  32
#define EDEN_MAX_CHAT     32
#define EDEN_NAME_CAP     24
#define EDEN_TEXT_CAP     64

#define EDEN_OK                  0
#define EDEN_ERR_NULL            1
#define EDEN_ERR_CAPACITY        2
#define EDEN_ERR_NOT_FOUND       3
#define EDEN_ERR_PRIVATE_DENIED  4
#define EDEN_ERR_OWNER_DENIED    5
#define EDEN_ERR_FUZZY_INPUT     6
#define EDEN_ERR_BAD_ARG         7

#define EDEN_SCOPE_ARENA    0
#define EDEN_SCOPE_PERSONAL 1

#define EDEN_KIND_HOUSE      1
#define EDEN_KIND_APT        2
#define EDEN_KIND_FILE       3
#define EDEN_KIND_LORE       4
#define EDEN_KIND_CHAR_PIECE 5
#define EDEN_KIND_BUILD      6
#define EDEN_KIND_LANDMARK   7

#define EDEN_PROV_FACT     1
#define EDEN_PROV_ESTIMATE 2

struct eden_model {
    uint32_t model_id;
    char     name[EDEN_NAME_CAP];
    int32_t  x;
    int32_t  y;
    int32_t  z;
    int32_t  sight_radius;
    int32_t  hear_radius;
    uint8_t  in_use;
};

struct eden_object {
    uint32_t object_id;
    uint32_t parent_object_id;
    uint32_t owner_id;
    uint32_t kind;
    uint32_t scope;
    uint32_t provenance;
    uint32_t version;
    uint64_t beat_updated;
    uint64_t prev_hash;
    uint64_t version_hash;
    uint64_t from_hash;
    int32_t  x;
    int32_t  y;
    int32_t  z;
    int32_t  w;
    int32_t  h;
    int32_t  d;
    uint8_t  r;
    uint8_t  g;
    uint8_t  b;
    char     label[EDEN_NAME_CAP];
    uint8_t  in_use;
};

struct eden_private_entry {
    uint32_t entry_id;
    uint32_t owner_id;
    uint32_t ref_object_id;
    uint64_t ref_version_hash;
    uint32_t provenance;
    uint64_t beat_created;
    uint64_t entry_hash;
    char     keyword[EDEN_NAME_CAP];
    char     text[EDEN_TEXT_CAP];
    uint8_t  in_use;
};

struct eden_chat_msg {
    uint32_t sender_id;
    int32_t  origin_x;
    int32_t  origin_y;
    int32_t  hear_radius;
    uint64_t beat;
    char     text[EDEN_TEXT_CAP];
    uint8_t  in_use;
};

struct eden_world {
    uint64_t beat;
    uint32_t next_object_id;
    uint32_t next_entry_id;
    uint64_t private_denied_count;
    uint64_t fuzzy_refused_count;
    struct eden_model         models[EDEN_MAX_MODELS];
    struct eden_object        objects[EDEN_MAX_OBJECTS];
    struct eden_private_entry privates[EDEN_MAX_PRIVATE];
    struct eden_chat_msg      chats[EDEN_MAX_CHAT];
    size_t chat_count;
};

int eden_world_init(struct eden_world *w);

int eden_model_register(
    struct eden_world *w,
    uint32_t model_id,
    char *name,
    int32_t x,
    int32_t y,
    int32_t z,
    int32_t sight_radius,
    int32_t hear_radius
);

int eden_model_move(
    struct eden_world *w,
    uint32_t model_id,
    int32_t new_x,
    int32_t new_y,
    int32_t new_z
);

int eden_object_create(
    struct eden_world *w,
    uint32_t owner_id,
    uint32_t parent_object_id,
    uint32_t kind,
    uint32_t scope,
    uint32_t provenance,
    uint64_t from_hash,
    char *label,
    int32_t x, int32_t y, int32_t z,
    int32_t width, int32_t height, int32_t depth,
    uint8_t r, uint8_t g, uint8_t b,
    uint32_t *out_object_id,
    uint64_t *out_version_hash
);

int eden_object_move(
    struct eden_world *w,
    uint32_t caller_id,
    uint32_t object_id,
    int32_t new_x, int32_t new_y, int32_t new_z,
    uint64_t *out_version_hash
);

/* Pure integer squared-distance circle checks (zero floats) */
int eden_circles_overlap(
    struct eden_world *w,
    uint32_t model_a,
    uint32_t model_b
);

int eden_model_can_see_object(
    struct eden_world *w,
    uint32_t viewer_id,
    uint32_t object_id
);

int eden_chat_say(
    struct eden_world *w,
    uint32_t sender_id,
    char *text
);

int eden_model_can_hear_chat(
    struct eden_world *w,
    uint32_t listener_id,
    size_t chat_index
);

/* Layer 3: strictly owner-only private space */
int eden_private_store(
    struct eden_world *w,
    uint32_t owner_id,
    char *keyword,
    char *text,
    uint32_t ref_object_id,
    uint64_t ref_version_hash,
    uint32_t provenance,
    uint32_t *out_entry_id,
    uint64_t *out_entry_hash
);

int eden_private_read(
    struct eden_world *w,
    uint32_t caller_id,
    uint32_t entry_id,
    struct eden_private_entry *out_entry
);

/* Return the latest entry for the caller's exact keyword. */
int eden_private_recall(
    struct eden_world *w,
    uint32_t caller_id,
    char *keyword,
    struct eden_private_entry *out_entry
);

/* Deterministic XML snapshot for screen reader + external read-only C++ viewer */
int eden_format_view_xml(
    struct eden_world *w,
    uint32_t viewer_id,
    struct shakti_diag_buf *out
);

#endif /* EDEN_WORLD_H */
