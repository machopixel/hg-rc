#include "../ai/unit_can.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../ai/group_profile.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/records10.h"
#include "gear_is.h"

/* 1.2's unit flag tests and the action gate that replaces Unit_CanJump (1.2 0x10010bb4..0x10010cd2). 1.2 reads the
   unit at +0x24 and the control block at +0x50: ours at +0x28 / +0x54. */
// FUNCTION: HGSIM12 0x10010bb4
int __cdecl Gear_IsBusy(UnitPtr obj)
{
    if (obj == 0)
        return 0;
    return (obj->gearRec->flags & 0x60e) != 0 ? 1 : 0;
}

// FUNCTION: HGSIM12 0x10010bf4
int __cdecl Gear_JetsCut(UnitPtr obj, int unused)
{
    (void)unused;
    if (obj == 0)
        return 0;
    return (obj->gearRec->stateFlags & 0x20) != 0 ? 1 : 0;
}

// FUNCTION: HGSIM12 0x10010c72
int __cdecl Gear_HasBit8(UnitPtr obj)
{
    if (obj == 0)
        return 0;
    return (obj->gearRec->flags & 8) != 0 ? 1 : 0;
}

// FUNCTION: HGSIM12 0x10010cb0
void __cdecl Gear_SetJetControl(UnitPtr obj)
{
    obj->control->at055 = 1;
}

// FUNCTION: HGSIM12 0x10010cd2
int __cdecl Gear_JetCheck(UnitPtr obj)
{
    int jets, busy;

    if (obj == 0)
        return 0;
    if ((obj->kind.s32 == 1 || obj->kind.s32 == 9) &&
        (obj->driver.s32 == 2 || (obj->driver.s32 == 3 && obj->owner.u32 == g_playerSelf))) {
        jets = Gear_JetsCut(obj, 0);
        busy = Gear_IsBusy(obj);
        if (jets == 0 && busy == 0)
            return 1;
        if (Gear_HasBit8(obj) != 0 && jets == 0)
            Gear_SetJetControl(obj);
        return 0;
    }
    return 1;
}
