#ifndef SOL_EDEN_SHELL
#define SOL_EDEN_SHELL
#include "eden_io.h"
#include <string.h>
#include "eden_garden.h"
#include "eden_sol_speed.h"
#include "eden_args.h"
#include "diag_fmt.c"
#include "eden_world.c"
#include "eden_zone.c"
#include "eden_garden.c"
#include "eden_sol_speed.c"

struct eden_zone eden_shell_garden;
struct eden_world eden_shell_stage;
char eden_shell_output[4096];

int eden_shell_write(long fd, char *s, long n)
{
    long count;
    while (n > 0) {
        count = sys_write(fd, s, n);
        if (count <= 0) return 1;
        s = s + count;
        n = n - count;
    }
    return 0;
}

int eden_shell_put(char *s)
{
    return eden_shell_write(1, s, kct_strlen(s));
}

int eden_shell_read(char *line, long cap)
{
    long used;
    int invalid;
    long status;
    char byte[1];
    used = 0;
    invalid = 0;
    while (1) {
        status = sys_read(0, byte, 1);
        if (status < 0) return -2;
        if (status == 0 || byte[0] == '\n') break;
        if (byte[0] == 0 || used == cap - 1) invalid = 1;
        if (!invalid) {
            line[used] = byte[0];
            used++;
        }
    }
    if (invalid) return -1;
    if (status == 0 && used == 0) return 0;
    while (used > 0 && line[used - 1] == 13) used--;
    line[used] = 0;
    return 1;
}

struct eden_model *eden_shell_model(char *name)
{
    size_t i;
    struct eden_model *m;
    for (i = 0; i < EDEN_MAX_MODELS; i++) {
        m = &eden_shell_garden.world.models[i];
        if (m->in_use && kct_strcmp(m->name, name) == 0) return m;
    }
    return NULL;
}

char *eden_shell_name(uint32_t id)
{
    size_t i;
    struct eden_model *m;
    for (i = 0; i < EDEN_MAX_MODELS; i++) {
        m = &eden_shell_garden.world.models[i];
        if (m->in_use && m->model_id == id) return m->name;
    }
    return "unknown";
}

int eden_shell_help(void)
{
    return eden_shell_put("EDEN GARDEN COMMANDS:\n  /loc /who /look /move x y z\n  /say text /shout text /ooc text /em action\n  /tell name text /inspect name /build name w h d r g b\n  /as name /xml /sol-speed /help /quit\n");
}

int eden_shell_error(int rc)
{
    struct shakti_diag_buf diag;
    if (rc == EDEN_ZONE_ERR_BOUNDS) return eden_shell_put("ERR: out of garden bounds\n");
    if (rc == EDEN_ZONE_ERR_OCCUPIED) return eden_shell_put("ERR: ground is occupied by a landmark or existing build\n");
    if (rc == EDEN_ZONE_ERR_RANGE) return eden_shell_put("ERR: target is out of range\n");
    if (rc == EDEN_ERR_PRIVATE_DENIED) return eden_shell_put("ERR: private space denied\n");
    if (rc == EDEN_ERR_NOT_FOUND) return eden_shell_put("ERR: target not found\n");
    if (rc == EDEN_ZONE_ERR_SYNTAX) return eden_shell_put("ERR: unknown command or bad syntax (type /help)\n");
    shakti_diag_init(&diag, eden_shell_output, 4096);
    ez_puts(&diag, "ERR: code=");
    shakti_diag_put_i64(&diag, rc);
    shakti_diag_putc(&diag, '\n');
    return eden_shell_write(1, diag.data, diag.len);
}

int eden_shell_replay(void)
{
    struct shakti_diag_buf diag;
    int rc;
    shakti_diag_init(&diag, eden_shell_output, 4096);
    rc = eden_sol_speed_replay(&eden_shell_stage, &diag);
    if (rc != EDEN_OK) {
        eden_shell_error(rc);
        return 1;
    }
    return eden_shell_write(1, diag.data, diag.len);
}

int eden_shell_welcome(void)
{
    struct shakti_diag_buf diag;
    struct eden_zone *z;
    z = &eden_shell_garden;
    shakti_diag_init(&diag, eden_shell_output, 4096);
    ez_puts(&diag, "EDEN_SHELL: entered ");
    ez_puts(&diag, z->zone_name);
    ez_puts(&diag, " bounds=(");
    shakti_diag_put_i64(&diag, z->min_x);
    ez_puts(&diag, "..");
    shakti_diag_put_i64(&diag, z->max_x);
    ez_puts(&diag, ", ");
    shakti_diag_put_i64(&diag, z->min_y);
    ez_puts(&diag, "..");
    shakti_diag_put_i64(&diag, z->max_y);
    ez_puts(&diag, ", ");
    shakti_diag_put_i64(&diag, z->min_z);
    ez_puts(&diag, "..");
    shakti_diag_put_i64(&diag, z->max_z);
    ez_puts(&diag, ") houses=");
    shakti_diag_put_u64(&diag, eden_garden_count_kind(z, EDEN_KIND_HOUSE));
    ez_puts(&diag, " landmarks=");
    shakti_diag_put_u64(&diag, eden_garden_count_kind(z, EDEN_KIND_LANDMARK));
    shakti_diag_putc(&diag, '\n');
    return eden_shell_write(1, diag.data, diag.len);
}

int eden_shell(void)
{
    long argc;
    long i;
    struct kct_obj arg;
    char option[32];
    char line[256];
    int batch;
    int rc;
    int status;
    uint32_t active;
    struct eden_model *m;
    struct eden_world *world;
    struct shakti_diag_buf diag;
    arg.base = option;
    arg.cap = 32;
    batch = 0;
    active = 1;
    argc = kct_argc();
    for (i = 1; i < argc; i++) {
        if (kct_arg(i, &arg) < 0) return 2;
        if (argc == 2 && kct_strcmp(option, "--sol-speed") == 0) return eden_shell_replay();
        if (kct_strcmp(option, "--batch") == 0) batch = 1;
    }
    if (eden_garden_init(&eden_shell_garden) != EDEN_OK) return 1;
    world = &eden_shell_garden.world;
    if (eden_model_register(world, 1, "Tyler", 0, 0, 0, 50, 30) ||
        eden_model_register(world, 2, "Kimi", 4, 0, 0, 50, 30) ||
        eden_model_register(world, 3, "Sol", -4, 2, 0, 50, 30) ||
        eden_model_register(world, 4, "Astra", 0, 5, 0, 50, 30) ||
        eden_model_register(world, 5, "Claude", -3, -4, 0, 50, 30) ||
        eden_model_register(world, 6, "Gemini", 3, -4, 0, 50, 30)) return 1;
    if (eden_shell_welcome()) return 1;
    while (1) {
        if (!batch && (eden_shell_put("eden(") || eden_shell_put(eden_shell_name(active)) ||
                       eden_shell_put(")> "))) return 1;
        status = eden_shell_read(line, 256);
        if (status == 0) break;
        if (status == -2) {
            eden_shell_write(2, "ERR: could not read input\n", 26);
            return 1;
        }
        if (status == -1) {
            if (eden_shell_put("ERR: command too long or contains a NUL byte\n")) return 1;
            continue;
        }
        if (line[0] == 0) continue;
        if (kct_strcmp(line, "/quit") == 0 || kct_strcmp(line, "/exit") == 0) {
            if (eden_shell_put("BYE: leaving ") || eden_shell_put(eden_shell_garden.zone_name) ||
                eden_shell_put("\n")) return 1;
            return 0;
        }
        if (kct_strcmp(line, "/help") == 0) {
            if (eden_shell_help()) return 1;
            continue;
        }
        if (kct_strcmp(line, "/sol-speed") == 0) {
            if (eden_shell_replay()) return 1;
            continue;
        }
        shakti_diag_init(&diag, eden_shell_output, 4096);
        if (kct_strncmp(line, "/as ", 4) == 0) {
            m = eden_shell_model(line + 4);
            if (m == NULL) {
                ez_puts(&diag, "ERR: unknown resident '");
                ez_puts(&diag, line + 4);
                ez_puts(&diag, "'\n");
            } else {
                active = m->model_id;
                ez_puts(&diag, "ACTIVE: ");
                ez_puts(&diag, m->name);
                ez_puts(&diag, " (id=");
                shakti_diag_put_u64(&diag, active);
                ez_puts(&diag, ")\n");
            }
        } else if (kct_strcmp(line, "/xml") == 0) {
            if (!eden_format_view_xml(world, active, &diag)) {
                if (eden_shell_put("ERR: xml format failed\n")) return 1;
                continue;
            }
            shakti_diag_putc(&diag, '\n');
        } else {
            rc = eden_zone_exec_cmd(&eden_shell_garden, active, line, &diag);
            if (rc != EDEN_OK) {
                if (eden_shell_error(rc)) return 1;
                continue;
            }
        }
        if (diag.truncated || eden_shell_write(1, diag.data, diag.len)) return 1;
    }
    return 0;
}
#endif
