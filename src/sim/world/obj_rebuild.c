#include "../fx/fx_switch.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include <string.h>
#include "cache_dump.h"
#include "../fx/shot_unwatch.h"
#include "collide_nearest.h"
#include "collide_segment.h"
#include "obj_ray.h"
#include "model_radius.h"
#include "entry_find.h"
#include "../hud/cell_for.h"
#include "../fx/node_set.h"
#include "node_find.h"
#include "str_compare.h"
#include "../files/crt_str.h"
#include "../view/view.h"
#include "../view/mat3x4_invert.h"
#include "../util/util.h"
#include "bits_of.h"
#include "node_hide.h"
#include "../data/world.h"
#include "../data/debris.h"
#include "../data/consts9.h"
#include "../data/strings9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../crt/str_compare.h"
#include "../gear/model_radius.h"
#include "cell_for.h"
#include "node_set_3.h"

/* fld / fchs / fstp of a float: only the sign flips (the game never makes signalling NaNs). */
static uint32_t W8u_NegBits(uint32_t u)
{
    return u ^ 0x80000000u;
}

// FUNCTION: HGSIM 0x100291e3
void __cdecl Obj_RebuildPivot(NodePtr obj)
{
    /* five 3x4 matrices of the original frame: to the pivot (translation = -pivot position), the rotation, the
     * object's position, a work matrix and back from the pivot (translation = +pivot position) */
    uint32_t pivotM[12], rot[12], posM[12], work[12], back[12];
    MdlPtr pivot;
    NodePtr child;

    if ((obj->flags & 1) == 0)
        return;
    obj->flags = obj->flags & ~1u;
    Node_RebuildLocal(obj);
    Mat3x4_SetIdentity(pivotM);
    Mat3x4_SetIdentity(rot);
    Mat3x4_SetIdentity(posM);
    Mat3x4_SetIdentity(work);
    Mat3x4_SetIdentity(back);
    pivot = obj->object;
    if (pivot != 0) {
        pivotM[9] = W8u_NegBits(pivot->bounds[0].local[0].u32);
        pivotM[10] = W8u_NegBits(pivot->bounds[0].local[1].u32);
        pivotM[11] = W8u_NegBits(pivot->bounds[0].local[2].u32);
        Mem_Move(rot, NADDR(obj, local), sizeof(Mat34));
        rot[9] = 0;
        rot[10] = 0;
        rot[11] = 0;
        back[9] = pivot->bounds[0].local[0].u32;
        back[10] = pivot->bounds[0].local[1].u32;
        back[11] = pivot->bounds[0].local[2].u32;
        posM[9] = obj->local.m[9].u32;
        posM[10] = obj->local.m[10].u32;
        posM[11] = obj->local.m[11].u32;
    }
    Mat3x4_Multiply((const float *)rot, (const float *)pivotM, (float *)work);
    Mat3x4_Multiply((const float *)back, (const float *)work, (float *)work);
    Mat3x4_Multiply((const float *)posM, (const float *)work, (float *)NADDR(obj, local));
    Mem_Move(NADDR(obj, world), NADDR(obj, local), sizeof(Mat34));
    obj->flags = obj->flags | 0x8000;
    if (pivot != 0) {
        Obj_TransformVectors(pivot, (const float *)NADDR(obj, world));
        pivot->owner = obj;
    }
    for (child = obj->firstChild; child != 0; child = child->next)
        Obj_RebuildPivot(child);
    if (g_world.gridOn != 0 && obj->parent == 0)
        Cell_ForSceneObject(pivot);
}
