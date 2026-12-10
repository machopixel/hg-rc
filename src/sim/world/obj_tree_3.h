#ifndef HG_SIM_WORLD_OBJ_TREE_3_H
#define HG_SIM_WORLD_OBJ_TREE_3_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/hud_radar.h"

/*
 * Searches the tree of `obj` (sphere centre +0x60.., radius +0x6c; the children's bounding sphere +0x44..+0x50,
 * the child list [obj+0x28]+4, linked through +8, each child's object at +0x8c) for the object nearest to the
 * point (x, y, z) whose sphere, grown by r, contains it. *dist, *limit and *dx, *dy, *dz receive the distance, the
 * grown radius and the offset from the centre of the best one. Returns that object or 0; objects with flag 0x800
 * (word +0) are not taken as leaves.
 */
void *__cdecl Obj_TreeSphereTest(MdlPtr obj, float r, float *dist, float *limit, float x, float y, float z, float *dx,
                           float *dy, float *dz);

#endif
