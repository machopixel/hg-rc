#include "../view/view.h"
#include "camera_load.h"
#include "../util/access.h"
#include "../data/modelobject.h"
#include "../data/world.h"
#include "../data/sim9.h"

// FUNCTION: HGSIM 0x1008a37f
void __cdecl Cell_Hide(MdlPtr node)
{
    if (node == 0)
        return;
    if ((node->flags.u16 & 0x800) != 0)
        return;
    ObjList_Unlink(node);
    node->flags.u16 = (uint16_t)(node->flags.u16 | 0x800);
    if (g_world.currentCell == 0)
        return;
    if (node->chainNext != 0)
        (node->chainNext)->chainPrev = node->chainPrev;
    if (node->chainPrev != 0)
        (node->chainPrev)->chainNext = node->chainNext;
    node->chainPrev = 0;
    node->chainNext = 0;
}
