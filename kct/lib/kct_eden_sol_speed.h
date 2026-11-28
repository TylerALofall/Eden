#ifndef EDEN_SOL_SPEED_H
#define EDEN_SOL_SPEED_H

#include "eden_world.h"

/* Reinitialize a caller-owned stage, run the scene, and append its public
 * transcript to an initialized buffer. Publish the transcript on EDEN_OK. */
int eden_sol_speed_replay(struct eden_world *stage, struct shakti_diag_buf *out);

#endif /* EDEN_SOL_SPEED_H */
