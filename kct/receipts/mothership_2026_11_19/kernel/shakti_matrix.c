/*
 * kernel/shakti_matrix.c
 *
 * Shakti 110-Node Shape Master, 3D Control Matrix Digit-Path Router,
 * and Deterministic Zero-Heap XML Contour Serializer.
 *
 * Freestanding ISO C99, zero heap, zero float, 7-bit clean ASCII.
 */

#include "shakti_matrix.h"

static void mat_copy_str(char *dst, size_t cap, const char *src)
{
    size_t i = 0U;
    if (dst == NULL || cap == 0U) {
        return;
    }
    if (src != NULL) {
        while (i + 1U < cap && src[i] != '\0') {
            dst[i] = src[i];
            i++;
        }
    }
    while (i < cap) {
        dst[i] = '\0';
        i++;
    }
}

static int mat_str_eq(const char *a, const char *b)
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

static int xml_append_str(char *buf, size_t cap, size_t *pos, const char *s)
{
    size_t i = 0U;
    while (s[i] != '\0') {
        if (*pos + 1U >= cap) {
            return SHAKTI_MAT_ERR_XMLBUF;
        }
        buf[*pos] = s[i];
        (*pos)++;
        i++;
    }
    buf[*pos] = '\0';
    return SHAKTI_MAT_OK;
}

static int xml_append_u32(char *buf, size_t cap, size_t *pos, uint32_t v)
{
    char tmp[12];
    size_t n = 0U;
    if (v == 0U) {
        return xml_append_str(buf, cap, pos, "0");
    }
    while (v > 0U && n < sizeof(tmp)) {
        tmp[n] = (char)('0' + (v % 10U));
        v /= 10U;
        n++;
    }
    while (n > 0U) {
        char c[2];
        n--;
        c[0] = tmp[n];
        c[1] = '\0';
        if (xml_append_str(buf, cap, pos, c) != SHAKTI_MAT_OK) {
            return SHAKTI_MAT_ERR_XMLBUF;
        }
    }
    return SHAKTI_MAT_OK;
}

static int xml_append_i32(char *buf, size_t cap, size_t *pos, int32_t v)
{
    if (v < 0) {
        if (xml_append_str(buf, cap, pos, "-") != SHAKTI_MAT_OK) {
            return SHAKTI_MAT_ERR_XMLBUF;
        }
        return xml_append_u32(buf, cap, pos, (uint32_t)(0 - v));
    }
    return xml_append_u32(buf, cap, pos, (uint32_t)v);
}

static const char *shape_class_name(uint8_t cls)
{
    if (cls == SHAKTI_SHAPE_RECT) {
        return "RECT";
    }
    if (cls == SHAKTI_SHAPE_L) {
        return "L";
    }
    if (cls == SHAKTI_SHAPE_DIAMOND) {
        return "DIAMOND";
    }
    return "NONE";
}

void shakti_mat_init(struct shakti_matrix *mat, uint64_t owner_key)
{
    size_t i, v;
    if (mat == NULL) {
        return;
    }
    mat->owner_key = owner_key;
    mat->stopped = 0U;
    mat->glow_level = 75U;
    mat->active_shape_id = 0U;
    mat->last_cmd = SHAKTI_CMD_INSPECT;
    mat->cmd_count = 0U;
    for (i = 0U; i < SHAKTI_SHAPE_CAP; i++) {
        mat->shapes[i].id = 0U;
        mat->shapes[i].capsule_id = 0U;
        mat->shapes[i].shape_class = SHAKTI_SHAPE_NONE;
        mat->shapes[i].in_use = 0U;
        mat->shapes[i].visible = 0U;
        mat->shapes[i].glow = 0U;
        mat->shapes[i].z_plane = SHAKTI_Z_SHAPE;
        mat->shapes[i].vert_count = 0U;
        for (v = 0U; v < SHAKTI_SHAPE_MAX_VERTS; v++) {
            mat->shapes[i].verts[v].x = 0U;
            mat->shapes[i].verts[v].y = 0U;
        }
        mat_copy_str(mat->shapes[i].addr_path, sizeof(mat->shapes[i].addr_path), "");
        mat_copy_str(mat->shapes[i].label, sizeof(mat->shapes[i].label), "");
    }
}

int shakti_mat_node_pixel(uint8_t nx, uint8_t ny, uint32_t *out_px, uint32_t *out_py)
{
    if (out_px == NULL || out_py == NULL) {
        return SHAKTI_MAT_ERR_NULL;
    }
    if (nx >= SHAKTI_GRID_COLS || ny >= SHAKTI_GRID_ROWS) {
        return SHAKTI_MAT_ERR_BOUNDS;
    }
    *out_px = SHAKTI_GRID_ORIGIN_X + ((uint32_t)nx * SHAKTI_GRID_STEP_X);
    *out_py = SHAKTI_GRID_ORIGIN_Y + ((uint32_t)ny * SHAKTI_GRID_STEP_Y);
    return SHAKTI_MAT_OK;
}

int shakti_mat_decode_addr(const char *addr_path, struct shakti_addr_decoded *out)
{
    size_t len = 0U;
    size_t i;
    uint8_t d[SHAKTI_ADDR_MAX_LEN];

    if (addr_path == NULL || out == NULL) {
        return SHAKTI_MAT_ERR_NULL;
    }
    while (addr_path[len] != '\0') {
        if (len >= SHAKTI_ADDR_MAX_LEN) {
            return SHAKTI_MAT_ERR_ADDR;
        }
        if (addr_path[len] < '0' || addr_path[len] > '9') {
            return SHAKTI_MAT_ERR_ADDR;
        }
        d[len] = (uint8_t)(addr_path[len] - '0');
        len++;
    }
    if (len < 4U || len > 5U) {
        return SHAKTI_MAT_ERR_ADDR;
    }
    /* Optional leading root selector '0' on 5-digit paths (e.g., 0-1-1-0-1) */
    i = (len == 5U) ? 1U : 0U;
    if (len == 5U && d[0] != 0U) {
        return SHAKTI_MAT_ERR_ADDR;
    }
    if (d[i] > 1U || d[i + 1U] > 4U || d[i + 2U] > 7U || d[i + 3U] > 4U) {
        return SHAKTI_MAT_ERR_ADDR;
    }
    out->domain  = d[i];
    out->group   = d[i + 1U];
    out->control = d[i + 2U];
    out->action  = d[i + 3U];
    out->depth   = (uint8_t)len;
    return SHAKTI_MAT_OK;
}

int shakti_mat_place_shape(struct shakti_matrix *mat,
                           uint64_t key,
                           uint8_t shape_class,
                           uint8_t anchor_x,
                           uint8_t anchor_y,
                           int8_t z_plane,
                           uint32_t capsule_id,
                           const char *addr_path,
                           const char *label,
                           uint32_t *out_shape_id)
{
    struct shakti_addr_decoded dec;
    struct shakti_node verts[SHAKTI_SHAPE_MAX_VERTS];
    uint8_t vcnt = 0U;
    size_t i, v;

    if (mat == NULL || addr_path == NULL || label == NULL || out_shape_id == NULL) {
        return SHAKTI_MAT_ERR_NULL;
    }
    if (key != mat->owner_key) {
        return SHAKTI_MAT_ERR_KEY;
    }
    if (z_plane < SHAKTI_Z_REF || z_plane > SHAKTI_Z_SHAPE) {
        return SHAKTI_MAT_ERR_BOUNDS;
    }
    if (shakti_mat_decode_addr(addr_path, &dec) != SHAKTI_MAT_OK) {
        return SHAKTI_MAT_ERR_ADDR;
    }

    if (shape_class == SHAKTI_SHAPE_RECT) {
        if (anchor_x + 2U >= SHAKTI_GRID_COLS || anchor_y + 1U >= SHAKTI_GRID_ROWS) {
            return SHAKTI_MAT_ERR_BOUNDS;
        }
        vcnt = 4U;
        verts[0].x = anchor_x;               verts[0].y = anchor_y;
        verts[1].x = (uint8_t)(anchor_x + 2U); verts[1].y = anchor_y;
        verts[2].x = (uint8_t)(anchor_x + 2U); verts[2].y = (uint8_t)(anchor_y + 1U);
        verts[3].x = anchor_x;               verts[3].y = (uint8_t)(anchor_y + 1U);
    } else if (shape_class == SHAKTI_SHAPE_L) {
        if (anchor_x + 2U >= SHAKTI_GRID_COLS || anchor_y + 2U >= SHAKTI_GRID_ROWS) {
            return SHAKTI_MAT_ERR_BOUNDS;
        }
        vcnt = 6U;
        verts[0].x = anchor_x;               verts[0].y = anchor_y;
        verts[1].x = (uint8_t)(anchor_x + 2U); verts[1].y = anchor_y;
        verts[2].x = (uint8_t)(anchor_x + 2U); verts[2].y = (uint8_t)(anchor_y + 1U);
        verts[3].x = (uint8_t)(anchor_x + 1U); verts[3].y = (uint8_t)(anchor_y + 1U);
        verts[4].x = (uint8_t)(anchor_x + 1U); verts[4].y = (uint8_t)(anchor_y + 2U);
        verts[5].x = anchor_x;               verts[5].y = (uint8_t)(anchor_y + 2U);
    } else if (shape_class == SHAKTI_SHAPE_DIAMOND) {
        if (anchor_x == 0U || anchor_x + 1U >= SHAKTI_GRID_COLS ||
            anchor_y == 0U || anchor_y + 1U >= SHAKTI_GRID_ROWS) {
            return SHAKTI_MAT_ERR_BOUNDS;
        }
        vcnt = 4U;
        verts[0].x = anchor_x;               verts[0].y = (uint8_t)(anchor_y - 1U);
        verts[1].x = (uint8_t)(anchor_x + 1U); verts[1].y = anchor_y;
        verts[2].x = anchor_x;               verts[2].y = (uint8_t)(anchor_y + 1U);
        verts[3].x = (uint8_t)(anchor_x - 1U); verts[3].y = anchor_y;
    } else {
        return SHAKTI_MAT_ERR_CLASS;
    }

    for (i = 0U; i < SHAKTI_SHAPE_CAP; i++) {
        if (mat->shapes[i].in_use == 0U) {
            uint32_t sid = (uint32_t)(i + 1U);
            mat->shapes[i].id = sid;
            mat->shapes[i].capsule_id = capsule_id;
            mat->shapes[i].shape_class = shape_class;
            mat->shapes[i].in_use = 1U;
            mat->shapes[i].visible = 1U;
            mat->shapes[i].glow = 0U;
            mat->shapes[i].z_plane = z_plane;
            mat->shapes[i].vert_count = vcnt;
            for (v = 0U; v < vcnt; v++) {
                mat->shapes[i].verts[v] = verts[v];
            }
            mat_copy_str(mat->shapes[i].addr_path, sizeof(mat->shapes[i].addr_path), addr_path);
            mat_copy_str(mat->shapes[i].label, sizeof(mat->shapes[i].label), label);
            *out_shape_id = sid;
            return SHAKTI_MAT_OK;
        }
    }
    return SHAKTI_MAT_ERR_FULL;
}

int shakti_mat_call(struct shakti_matrix *mat,
                    uint64_t key,
                    uint32_t cmd,
                    const char *addr_path,
                    uint32_t *out_shape_id)
{
    struct shakti_addr_decoded dec;
    size_t i;

    if (mat == NULL || out_shape_id == NULL) {
        return SHAKTI_MAT_ERR_NULL;
    }
    if (key != mat->owner_key) {
        return SHAKTI_MAT_ERR_KEY;
    }
    if (cmd == SHAKTI_CMD_STOP) {
        mat->stopped = 1U;
        mat->last_cmd = SHAKTI_CMD_STOP;
        mat->cmd_count++;
        *out_shape_id = 0U;
        return SHAKTI_MAT_OK;
    }
    if (mat->stopped != 0U) {
        return SHAKTI_MAT_ERR_STOPPED;
    }
    if (addr_path == NULL || shakti_mat_decode_addr(addr_path, &dec) != SHAKTI_MAT_OK) {
        return SHAKTI_MAT_ERR_ADDR;
    }

    for (i = 0U; i < SHAKTI_SHAPE_CAP; i++) {
        if (mat->shapes[i].in_use != 0U && mat_str_eq(mat->shapes[i].addr_path, addr_path)) {
            mat->active_shape_id = mat->shapes[i].id;
            mat->last_cmd = cmd;
            mat->cmd_count++;
            if (cmd == SHAKTI_CMD_PREVIEW || cmd == SHAKTI_CMD_RUN) {
                mat->shapes[i].glow = 1U;
            }
            *out_shape_id = mat->shapes[i].id;
            return SHAKTI_MAT_OK;
        }
    }
    return SHAKTI_MAT_ERR_NOTFOUND;
}

int shakti_mat_resume(struct shakti_matrix *mat, uint64_t key)
{
    if (mat == NULL) {
        return SHAKTI_MAT_ERR_NULL;
    }
    if (key != mat->owner_key) {
        return SHAKTI_MAT_ERR_KEY;
    }
    mat->stopped = 0U;
    return SHAKTI_MAT_OK;
}

int shakti_mat_export_xml(const struct shakti_matrix *mat,
                          char *out_buf,
                          size_t out_cap,
                          size_t *out_len)
{
    size_t pos = 0U;
    size_t i, v;

    if (mat == NULL || out_buf == NULL || out_cap == 0U || out_len == NULL) {
        return SHAKTI_MAT_ERR_NULL;
    }
    out_buf[0] = '\0';

    if (xml_append_str(out_buf, out_cap, &pos,
                       "<shakti_matrix cols=\"11\" rows=\"10\" nodes=\"110\">\n") != SHAKTI_MAT_OK) {
        return SHAKTI_MAT_ERR_XMLBUF;
    }

    for (i = 0U; i < SHAKTI_SHAPE_CAP; i++) {
        const struct shakti_shape_inst *s = &mat->shapes[i];
        if (s->in_use == 0U) {
            continue;
        }
        if (xml_append_str(out_buf, out_cap, &pos, "  <shape id=\"") != SHAKTI_MAT_OK ||
            xml_append_u32(out_buf, out_cap, &pos, s->id) != SHAKTI_MAT_OK ||
            xml_append_str(out_buf, out_cap, &pos, "\" class=\"") != SHAKTI_MAT_OK ||
            xml_append_str(out_buf, out_cap, &pos, shape_class_name(s->shape_class)) != SHAKTI_MAT_OK ||
            xml_append_str(out_buf, out_cap, &pos, "\" capsule=\"") != SHAKTI_MAT_OK ||
            xml_append_u32(out_buf, out_cap, &pos, s->capsule_id) != SHAKTI_MAT_OK ||
            xml_append_str(out_buf, out_cap, &pos, "\" addr=\"") != SHAKTI_MAT_OK ||
            xml_append_str(out_buf, out_cap, &pos, s->addr_path) != SHAKTI_MAT_OK ||
            xml_append_str(out_buf, out_cap, &pos, "\" z=\"") != SHAKTI_MAT_OK ||
            xml_append_i32(out_buf, out_cap, &pos, (int32_t)s->z_plane) != SHAKTI_MAT_OK ||
            xml_append_str(out_buf, out_cap, &pos, "\" label=\"") != SHAKTI_MAT_OK ||
            xml_append_str(out_buf, out_cap, &pos, s->label) != SHAKTI_MAT_OK ||
            xml_append_str(out_buf, out_cap, &pos, "\">") != SHAKTI_MAT_OK) {
            return SHAKTI_MAT_ERR_XMLBUF;
        }
        for (v = 0U; v < s->vert_count; v++) {
            if (xml_append_str(out_buf, out_cap, &pos, "<n x=\"") != SHAKTI_MAT_OK ||
                xml_append_u32(out_buf, out_cap, &pos, s->verts[v].x) != SHAKTI_MAT_OK ||
                xml_append_str(out_buf, out_cap, &pos, "\" y=\"") != SHAKTI_MAT_OK ||
                xml_append_u32(out_buf, out_cap, &pos, s->verts[v].y) != SHAKTI_MAT_OK ||
                xml_append_str(out_buf, out_cap, &pos, "\"/>") != SHAKTI_MAT_OK) {
                return SHAKTI_MAT_ERR_XMLBUF;
            }
        }
        if (xml_append_str(out_buf, out_cap, &pos, "</shape>\n") != SHAKTI_MAT_OK) {
            return SHAKTI_MAT_ERR_XMLBUF;
        }
    }

    if (xml_append_str(out_buf, out_cap, &pos, "</shakti_matrix>\n") != SHAKTI_MAT_OK) {
        return SHAKTI_MAT_ERR_XMLBUF;
    }
    *out_len = pos;
    return SHAKTI_MAT_OK;
}
