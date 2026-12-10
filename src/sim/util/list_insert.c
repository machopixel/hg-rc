#include "../view/view.h"
#include "../data/animpair.h"
#include "../libm/hg_math.h"
#include "access.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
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
#include "list_insert.h"

/* Field of a structure at a byte offset. */

/* Pointers are stored as 32-bit values in the DLL's data. */



// FUNCTION: HGSIM 0x10088c9f
void __cdecl List_InsertBefore(MdlPtr node, CellHead *before)
{
    NodePtr owner;

    if (node == 0 || before == 0 || (node->flags.u16 & 0x800) != 0 || node->listPrev != 0 ||
        node->listNext != 0)
        return;
    owner = node->owner;
    if (owner != 0 && owner->parent != 0)
        return;
    if (before->list18 != 0)
        before->list18->listNext = node;
    node->listPrev = before->list18;
    before->list18 = node;
    node->listNext = CELL_MODEL(before);
}

// FUNCTION: HGSIM 0x1008f630
void __cdecl Pair_Start(AnimPair *pair)
{
    pair->state->state = 1;
    pair->state->prevState = 0;
}
