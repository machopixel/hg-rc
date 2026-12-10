#include "view.h"
#include "../libm/hg_math.h"
#include "../util/access.h"
#include "../data/modelobject.h"
#include "../world/bits_of.h"
#include "../hud/render_submit.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../world/world_all.h"

/* Field of a structure at a byte offset. */
/* Pointers are stored as 32-bit values in the DLL's data. */

// FUNCTION: HGSIM 0x10088d23
void __cdecl ObjList_Unlink(MdlPtr node)
{
    if (node == 0)
        return;
    if (node->listPrev != 0)
        (node->listPrev)->listNext = node->listNext;
    if (node->listNext != 0)
        (node->listNext)->listPrev = node->listPrev;
    node->listNext = 0;
    node->listPrev = 0;
}

