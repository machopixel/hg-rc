#include "../debug/debug_text.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../hud/fx_draw.h"
#include "../weapon/fx_new.h"
#include "../data/renderstate.h"
#include "../data/records10.h"
#include "gear_save.h"
#include "../world/node_copy.h"

// FUNCTION: HGSIM 0x1009d8b9
void __cdecl Gear_SaveSpawnTree(GearPtr p)
{
    UnitPtr q;
    int n;

    if (p == 0 || p->unit == 0)
        return;
    q = p->unit;
    n = q->number.s32;
    if (n > 0x19)
        return;
    g_copyBlock.spawnRecords[n] = Node_CopyTree(NPTR((q->node)));
}
