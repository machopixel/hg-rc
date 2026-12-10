#include "../weapon/obj_box.h"
#include "../data/quadnode.h"
#include "../data/modelobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../fx/shot_unwatch.h"
#include "collide_segment.h"
#include "debris_find.h"
#include "box_new.h"
#include "grid_free.h"
#include "grid_free_2.h"
#include "../util/access.h"
#include "hg_heap.h"
#include "../ai/unit_pick.h"
#include "node_hide.h"
#include "obj_bounds.h"
#include "../data/radio.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../crt/box_new.h"
#include "obj_box.h"
#include "../gear/model_bounding.h"

// FUNCTION: HGSIM 0x1002fa3f
void __cdecl Obj_EnsureBox(MdlPtr obj)
{
    QuadNode *block;

    if (obj == 0)
        return;
    if ((obj->flags.u16 & 0x200) != 0)
        return;
    if (obj->box == 0)
        obj->box = Box_New();
    block = obj->box;
    if (block == 0)
        return;
    Model_BoundingBox(obj, &block->bounds[0].f32, &block->bounds[1].f32, &block->bounds[2].f32, &block->bounds[3].f32, &block->bounds[4].f32, &block->bounds[5].f32);
    obj->flags.u16 |= 0x200;
}

// FUNCTION: HGSIM 0x1002d1c0
int __cdecl Obj_BoxContainsXZ(MdlPtr obj, float a, int unused, float b)
{
    const QuadNode *block;

    Obj_EnsureBox(obj);
    block = obj->box;
    if (block == 0)
        return 0;
    if (a >= block->bounds[0].f32 && a <= block->bounds[1].f32 &&
        b >= block->bounds[4].f32 && b <= block->bounds[5].f32)
        return 1;
    return 0;
}

// FUNCTION: HGSIM 0x1002feef
void __cdecl Obj_FreeBox(MdlPtr obj)
{
    uint8_t *block;

    if (obj == 0)
        return;
    block = obj->box;
    if (block == 0)
        return;
    switch (obj->at034.s32) {
    case 0:
        W4u_HeapFree((void *)(uintptr_t)(block));
        break;
    case 5:
        Grid_FreeTree((void *)(uintptr_t)block);
        break;
    case 8:
        Grid_Free((void *)(uintptr_t)block);
        break;
    default:
        break;
    }
    obj->box = 0;
}
