#include "../fx/gear_next.h"
#include "../data/scenenode.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../data/gearblock.h"
#include "../misc/fns.h"
#include "../data/world.h"
#include "../data/records10.h"
#include "weapon_target.h"

// FUNCTION: HGSIM 0x100d709d
void __cdecl Weapon_TargetPoint(UnitPtr obj, uint32_t *a, uint32_t *b, uint32_t *c, WSlotPtr q)
{
    GearPtr block = obj->gearRec;

    if (q->inUse.s32 != -1) {
        NodePtr target = block->mountNodes[q->at11c];

        if (target != 0)
            Node_GetPosition(NPTR(target), a, b, c);
    } else {
        Node_GetPosition(obj->at04c, a, b, c);
    }
}
