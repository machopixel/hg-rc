#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../crt/crt_f_2.h"
#include "../gfx/resource_load.h"
#include "../files/crt_str.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "anim_set.h"
#include "anim_setup_2.h"

// FUNCTION: HGSIM 0x1004f158
void __cdecl Anim_SetupUnit(UnitPtr obj)
{
    GearPtr block = obj->gearRec;

    obj->at094.u32 = 0;
    obj->animFlags.u32 = block->animKind;
    if (g_animBusy == 0)
        Anim_SetKindFlags(obj);
}
