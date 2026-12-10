#ifndef HG_SIM_AI_UNIT_BOX_H
#define HG_SIM_AI_UNIT_BOX_H
#include "../util/access.h"
#include <stdint.h>
#include "../weapon/damage_part.h"

/* 0 when ent or obj is 0. Otherwise, with node = (*ent)+0x48: p = Node_GetPosition(node), q = Node_WorldPoint(node),
 * r = Vec_Add(x, y, z, -p), r = Vec_RotateXYZ(r, -q), and returns the original 0x100687a3(*ent + 0x284,
 * r, float obj+0x53c, outX, outY, outZ). NOTE: 0x100687a3 stays original (it reads three of its own locals
 * before writing them), so its result depends on what earlier calls left on the stack, here as in the game. */
int __cdecl Unit_BoxCollide(GearPtr obj, GearPtr ent, float x, float y, float z, float *outX,
                         float *outY, float *outZ);

#endif
