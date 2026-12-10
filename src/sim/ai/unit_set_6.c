#include "../util/util.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "unit_set_6.h"

// FUNCTION: HGSIM 0x100c274a
void __cdecl Unit_SetJumpjetEnabled(UnitPtr obj, unsigned char value)
{
    obj->control->jumpjetEnabled = value;
}

// FUNCTION: HGSIM 0x100c48c9
void __cdecl Unit_StopAndStand(UnitPtr obj)
{
    if (obj != 0 && obj->control != 0) {
        obj->control->at008.u32 = 0;
        obj->control->crouch = 0;
    }
}
