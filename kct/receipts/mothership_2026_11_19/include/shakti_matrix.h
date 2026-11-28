/*
 * include/shakti_matrix.h
 *
 * Shakti 110-Node Shape Master, 3D Control Matrix Digit-Path Router,
 * and Deterministic Zero-Heap XML Contour Serializer.
 *
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 *
 * Grid contract (SHAKTI / NODE SHAPE MASTER):
 *   - 10 x 9 cells / 110 nodes: X in [0..10], Y in [0..9].
 *   - Z planes: Z = -2 (Reference), Z = -1 (Glow), Z = 0 (Shapes / Nodes).
 *   - Canvas integer geometry: 1900x1200, origin (190,150), step (152,100).
 *   - Build-once shape classes: RECT (4 nodes), L (6 nodes), DIAMOND (4 nodes).
 *   - Digit-path addressing: one decimal digit selects one child across
 *     Domain -> Group -> Control -> Action (e.g. CALL 01101).
 *   - Geometric memory shapes serialize deterministically to bounded XML.
 */

#ifndef SHAKTI_MATRIX_H
#define SHAKTI_MATRIX_H

#include <stdint.h>
#include <stddef.h>

#define SHAKTI_GRID_COLS          11U /* X = 0..10 */
#define SHAKTI_GRID_ROWS          10U /* Y = 0..9  */
#define SHAKTI_GRID_NODES         110U

#define SHAKTI_CANVAS_W           1900U
#define SHAKTI_CANVAS_H           1200U
#define SHAKTI_GRID_ORIGIN_X      190U
#define SHAKTI_GRID_ORIGIN_Y      150U
#define SHAKTI_GRID_STEP_X        152U
#define SHAKTI_GRID_STEP_Y        100U

#define SHAKTI_Z_REF              (-2)
#define SHAKTI_Z_GLOW             (-1)
#define SHAKTI_Z_SHAPE            0

#define SHAKTI_SHAPE_NONE         0U
#define SHAKTI_SHAPE_RECT         1U /* 2x1 cells: (x,y)-(x+2,y)-(x+2,y+1)-(x,y+1) */
#define SHAKTI_SHAPE_L            2U /* L contour: 6 vertices around (x,y)..(x+2,y+2) */
#define SHAKTI_SHAPE_DIAMOND      3U /* 4 vertices centered at (x,y): N,E,S,W */

#define SHAKTI_SHAPE_MAX_VERTS    8U
#define SHAKTI_SHAPE_CAP          32U
#define SHAKTI_ADDR_MAX_LEN       8U
#define SHAKTI_LABEL_MAX          32U

/* 3D Control Matrix commands */
#define SHAKTI_CMD_INSPECT        0U
#define SHAKTI_CMD_PREVIEW        1U
#define SHAKTI_CMD_RUN            2U
#define SHAKTI_CMD_STOP           3U

/* Return codes */
#define SHAKTI_MAT_OK             0
#define SHAKTI_MAT_ERR_NULL       (-1)
#define SHAKTI_MAT_ERR_KEY        (-2)
#define SHAKTI_MAT_ERR_BOUNDS     (-3)
#define SHAKTI_MAT_ERR_CLASS      (-4)
#define SHAKTI_MAT_ERR_FULL       (-5)
#define SHAKTI_MAT_ERR_ADDR       (-6)
#define SHAKTI_MAT_ERR_NOTFOUND   (-7)
#define SHAKTI_MAT_ERR_STOPPED    (-8)
#define SHAKTI_MAT_ERR_XMLBUF     (-9)

struct shakti_node {
    uint8_t x;
    uint8_t y;
};

struct shakti_shape_inst {
    uint32_t id;
    uint32_t capsule_id; /* Linked atomic capsule from shakti_slots */
    uint8_t  shape_class;
    uint8_t  in_use;
    uint8_t  visible;
    uint8_t  glow;
    int8_t   z_plane;
    uint8_t  vert_count;
    struct shakti_node verts[SHAKTI_SHAPE_MAX_VERTS];
    char     addr_path[SHAKTI_ADDR_MAX_LEN + 1U];
    char     label[SHAKTI_LABEL_MAX];
};

struct shakti_addr_decoded {
    uint8_t domain;  /* 0=SYSTEM, 1=WORKSPACE */
    uint8_t group;   /* 0=INPUTS, 1=FILES, 2=TOOLS, 3=REVIEW, 4=DISPLAY */
    uint8_t control; /* 0..7 (Open, Find, Compare, Map, Draw, Save, Run Log, Stop) */
    uint8_t action;  /* 0..4 (Preview, Run, Pause, Resume, Restore) */
    uint8_t depth;   /* Number of digits in path (4 or 5) */
};

struct shakti_matrix {
    uint64_t owner_key;
    uint8_t  stopped;
    uint8_t  glow_level; /* 0..100 */
    uint32_t active_shape_id;
    uint32_t last_cmd;
    uint32_t cmd_count;
    struct shakti_shape_inst shapes[SHAKTI_SHAPE_CAP];
};

void shakti_mat_init(struct shakti_matrix *mat, uint64_t owner_key);
int  shakti_mat_node_pixel(uint8_t nx, uint8_t ny, uint32_t *out_px, uint32_t *out_py);
int  shakti_mat_decode_addr(const char *addr_path, struct shakti_addr_decoded *out);
int  shakti_mat_place_shape(struct shakti_matrix *mat,
                            uint64_t key,
                            uint8_t shape_class,
                            uint8_t anchor_x,
                            uint8_t anchor_y,
                            int8_t z_plane,
                            uint32_t capsule_id,
                            const char *addr_path,
                            const char *label,
                            uint32_t *out_shape_id);
int  shakti_mat_call(struct shakti_matrix *mat,
                     uint64_t key,
                     uint32_t cmd,
                     const char *addr_path,
                     uint32_t *out_shape_id);
int  shakti_mat_resume(struct shakti_matrix *mat, uint64_t key);
int  shakti_mat_export_xml(const struct shakti_matrix *mat,
                           char *out_buf,
                           size_t out_cap,
                           size_t *out_len);

#endif /* SHAKTI_MATRIX_H */
