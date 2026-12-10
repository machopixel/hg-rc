#include "ai_turn.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "unit_can_2.h"
#include "ai_set.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "mono_show.h"
#include "image_load.h"
#include "image_free.h"
#include "audio_mission.h"
#include "hud_draw.h"
#include "../data/states.h"
#include "unit_set_6.h"

// FUNCTION: HGSIM 0x100c0423
int __cdecl Ai_TurnAndFire(UnitPtr obj)
{
    float f;

    Unit_SetTargetKey(obj, obj->partnerKey.s16);
    f = Ai_HeadingSpeed(obj);
    Ai_SetTurnSpeed(obj, f);
    return Ai_FireTick(obj, Bits_OfFloat(f));
}

// FUNCTION: HGSIM 0x100c0471
int __cdecl Ai_TurnFireApproach(UnitPtr obj)
{
    int result = 0;
    float f;

    Unit_SetTargetKey(obj, obj->partnerKey.s16);
    f = Unit_HeadingError(obj);
    Ai_FireTick(obj, Bits_OfFloat(f));
    if (W6G_CALL_100fcb70((double)f) > g_stateOne)
        (void)Ai_HeadingSpeed(obj);
    if (obj->targetRange.f32 > g_state5000 && !(f > g_stateOne)) {
        Unit_StopAndCrouch(obj);
        obj->control->at008.u32 = 0;
        obj->control->at026 = 1;
    } else {
        result = 1;
    }
    if (result == 1)
        Unit_StopAndStand(obj);
    return result;
}

// FUNCTION: HGSIM 0x100c0ac4
uint32_t __cdecl Ai_TurnFireStop(UnitPtr obj, int16_t value)
{
    uint32_t r;

    Unit_SetTargetKey(obj, value);
    Ai_FireTick(obj, Bits_OfFloat(Ai_HeadingSpeed(obj)));
    r = obj->gearRec->at4f4;
    obj->control->at008.u32 = 0x3c800000u;
    return r;
}

// FUNCTION: HGSIM 0x100c0fc4
void __cdecl Ai_TurnFireContact(UnitPtr obj, int16_t value)
{
    float f;
    CtrlPtr block;

    Unit_SetTargetKey(obj, value);
    if ((int8_t)obj->control->at059 == 0) {
        if (Unit_ContactTest(obj) == 0)
            f = Ai_HeadingSpeed(obj);
        else
            f = Unit_HeadingError(obj);
    } else {
        f = Ai_HeadingSpeed(obj);
    }
    Ai_FireTick(obj, Bits_OfFloat(f));
    block = obj->control;
    block->at008.u32 = 0x3c800000u;
}
