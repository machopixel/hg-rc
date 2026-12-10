#include "../hud/hud_radar.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../ai/vec_add.h"
#include <stdint.h>
#include "../hud/mat2_get.h"
#include "../weapon/gear_explode.h"
#include "../fx/vec_length.h"
#include "node_world.h"
#include "../util/util.h"
#include "bits_of.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../util/vec_length.h"
#include "obj_tree_3.h"

// FUNCTION: HGSIM 0x10067356
void *__cdecl Obj_TreeSphereTest(MdlPtr obj, float r, float *dist, float *limit, float x, float y, float z, float *dx,
                           float *dy, float *dz)
{
    void *best = 0;
    void *hit;
    NodePtr list;
    NodePtr node;
    float childDist, childLimit = Float_OfBits(0x7f7fc99eu);
    float childDx, childDy, childDz;

    *dx = x - obj->bounds[1].world[0].f32;
    *dy = y - obj->bounds[1].world[1].f32;
    *dz = z - obj->bounds[1].world[2].f32;
    *limit = obj->bounds[1].radius.f32 + r;
    *dist = (float)Vec_Length(*dx, *dy, *dz);
    if (*dist >= *limit)
        return 0;
    list = obj->owner;
    if (list == 0 || list->firstChild == 0) {
        if (!(*dist >= *limit) && (obj->flags.u16 & 0x800) == 0)
            best = obj;
        return best;
    }
    *dx = x - obj->bounds[0].world[0].f32;
    *dy = y - obj->bounds[0].world[1].f32;
    *dz = z - obj->bounds[0].world[2].f32;
    *limit = obj->bounds[0].radius.f32 + r;
    *dist = (float)Vec_Length(*dx, *dy, *dz);
    if (*dist > *limit) {
        childDist = Float_OfBits(0x7f7fc99eu);
        childLimit = Float_OfBits(0x7f7fc99eu);
        best = 0;
    } else {
        best = obj;
    }
    for (node = list->firstChild; node != 0; node = node->next) {
        hit = Obj_TreeSphereTest(node->object, r, &childDist, &childLimit, x, y, z, &childDx, &childDy,
                           &childDz);
        if (hit != 0 && !(childDist >= *dist)) {
            *dist = childDist;
            *limit = childLimit;
            *dx = childDx;
            *dy = childDy;
            *dz = childDz;
            best = hit;
        }
    }
    return best;
}
