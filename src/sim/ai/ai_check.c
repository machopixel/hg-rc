#include "ai_check.h"
#include "../data/tararchive.h"
#include "../data/units.h"
#include "timer_run.h"
#include "image_load.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "audio_mission.h"
#include "entry_collect.h"
#include "target_step.h"
#include "../crt/crt_c.h"
#include "../data/states.h"
#include "unit_set_6.h"
static const double g_state360B = 360.0;  /* (was 0x1012bbb0) */

// FUNCTION: HGSIM 0x100bf9a1
void __cdecl Ai_ClearOrder(UnitPtr obj)
{
    Unit_SetJumpjetEnabled(obj, 0);
    obj->at1fa.u16 = obj->aiOrder.u16;
    obj->aiOrder.u16 = 0xffff;
    obj->orderTime.u32 = 0;
    obj->orderTimer.u32 = 0;
    obj->orderStep.u32 = 0;
    obj->orderValue.u32 = 0;
    obj->orderKey.u16 = obj->partnerKey.u16;
    Unit_SetTargetKey(obj, (short)(obj->partnerKey.u16));
}

// FUNCTION: HGSIM 0x100c1853
int __cdecl Ai_CheckEngage(UnitPtr obj)
{
    int result;
    int code;

    if (Ai_ShotsNear(obj) == 0) {
        result = 1;
        code = 0x16;
    } else if (Ai_TargetInRange(obj) != 0) {
        result = -1;
        code = 0x17;
    } else {
        result = 0;
        code = -1;
    }
    obj->aiNext.s32 = code;
    return result;
}

// FUNCTION: HGSIM 0x100c34b7
float __cdecl Unit_BearingTo(UnitPtr obj, int16_t key)
{
    uint32_t old = obj->selection.u32;
    float result;

    Unit_SetTargetKey(obj, (short)((uint16_t)key));
    result = (float)W5A_FMOD((double)Unit_HeadingError(obj) + g_state360B, 360.0);
    Unit_SetTargetKey(obj, (short)((uint16_t)old));
    return result;
}

// FUNCTION: HGSIM 0x100c4da3
int __cdecl Unit_HasNearEntries(UnitPtr obj)
{
    u32a *out = 0;
    int count;

    if (obj == 0)
        return -1;
    count = Entry_CollectNear(Float_OfBits(obj->posX.u32), Float_OfBits(obj->posY.u32), Float_OfBits(obj->posZ.u32), Float_OfBits(0x46dac000u), &out);
    if (count != 0 && out != 0)
        return 1;
    return 0;
}
