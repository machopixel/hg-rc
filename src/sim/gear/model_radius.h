#ifndef HG_SIM_GEAR_MODEL_RADIUS_H
#define HG_SIM_GEAR_MODEL_RADIUS_H
#include "../util/access.h"
#include <stdint.h>
#include "../world/model_radius.h"

/*
 * Transforms the position (+0, +4, +8) of each vertex of the block into (+0xc, +0x10, +0x14)
 * with rotation and translation, and the direction (+0xc, +0x10, +0x14) of each normal into
 * (+0x18, +0x1c, +0x20) with the rotation only.
 */
void __cdecl Model_TransformBlock(struct MeshBlock *block, const float *m);

#endif
