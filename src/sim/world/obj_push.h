#ifndef HG_SIM_WORLD_OBJ_PUSH_H
#define HG_SIM_WORLD_OBJ_PUSH_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/hud_draw_9.h"
#include "../libm/hg_math.h"

/*
 * Moves the point (*x, *y, *z) out of the first object of the cell lists g_visibleCells (after World_CellsNear(*x, *z))
 * that it is inside of (Obj_TreeSphereTest with the radius obj+0x53c, nodes of type 6 without flag 0x100 in word +2):
 * for a hit whose word +2 has 0x50 in bits 4..7 only an effect is placed (when the length of obj+0x548.. exceeds
 * the float at g_rangeZero) and 0 is returned; otherwise the push direction goes to the floats g_collide.push..60, the
 * point is set on the hit's surface, the velocity obj+0x548.. is turned along the direction and *hit = the hit,
 * returning 1. *hit is cleared for every list.
 */
int __cdecl Obj_PushOutOfCells(GearPtr obj, float *x, float *y, float *z, MdlPtr *hit);

/*
 * Bounding box of a node and (recursively) its first child (+4) and next sibling (+8): Obj_Bounds of the
 * node's object (+0x8c) moved by the node's offset (+0x30..+0x38) and grown by the boxes of the child and the
 * sibling. Writes the six floats and returns 1; returns 0 when an argument is null.
 */
int __cdecl Node_TreeBounds(NodePtr node, float *minX, float *maxX, float *minY, float *maxY, float *minZ, float *maxZ);

#endif
