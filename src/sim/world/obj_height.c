#include "obj_height.h"
#include "../data/modelobject.h"
#include "poly_contains.h"
#include "node_next.h"
#include "../files/draw_alloc.h"
#include "../util/access.h"
#include "collide_segment.h"
#include "../ai/entry_collect.h"
#include "node_set_2.h"
#include "../data/weapons.h"
#include "../data/tables9.h"
#include "../data/sim9.h"
#include "../data/strings10.h"
#include "../fx/effectslot_start.h"
#include "grid_height.h"
#include "node_first.h"

// FUNCTION: HGSIM 0x10028f38
void __cdecl Obj_ReleaseTree(void *obj, ObjectDoneRt done, int b)
{
    NodePtr other;

    if (obj == 0)
        return;
    other = Node_FirstChild(obj);
    if (other != 0)
        Obj_ReleaseTree(other, done, b);
    other = Node_Next(obj);
    if (other != 0)
        Obj_ReleaseTree(other, done, b);
    Fade_Start(obj, done, b);
}

// FUNCTION: HGSIM 0x1002d349
int __cdecl Obj_HeightTest(MdlPtr obj, float a, float b, float c)
{
    if (obj->box != 0)
        return Grid_HeightAt((const void *)(BYTES(obj->box)), obj->firstBlock, a, b, c) & 1;
    return Mesh_FindFloor(obj, a, b, c);
}
