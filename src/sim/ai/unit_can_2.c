#include "unit_can_2.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/game9.h"

// FUNCTION: HGSIM 0x100c3eb5
int __cdecl Unit_CanAct(GearPtr obj)
{
    UnitPtr q;

    if (obj->at4f4 == 0)
        return 0;
    q = obj->unit;
    if ((int8_t)q->control->at059 == 1)
        return 0;
    if (q->at264 != 0)
        return 0;
    if (q->aiOrder.s16 == 10)
        return 0;
    return 1;
}

// FUNCTION: HGSIM 0x100c4898
void __cdecl Unit_StopAndCrouch(UnitPtr obj)
{
    if (obj == 0 || obj->control == 0)
        return;
    obj->control->at008.u32 = 0;
    obj->control->crouch = 1;
}

// FUNCTION: HGSIM 0x100c4966
int __cdecl Unit_NextTargetSlot(UnitPtr obj, int *out)
{
    int32_t start;

    if (obj == 0) {
        *out = -1;
        return -1;
    }
    start = obj->at208.s32;
    do {
        obj->at208.s32 = (int32_t)((uint32_t)obj->at208.s32 + 1u);
        if (obj->at208.s32 == 3)
            obj->at208.s32 = 0;
    } while ((int32_t)obj->at20c[obj->at208.s32] == -1 && obj->at208.s32 != start);
    if (obj->at208.s32 == start) {
        *out = -1;
        return -1;
    }
    *out = obj->at208.s32;
    return (int32_t)obj->at20c[obj->at208.s32];
}
