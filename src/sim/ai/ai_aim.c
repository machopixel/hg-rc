#include "ai_aim_2.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "image_load.h"
#include "audio_mission.h"
#include "../util/access.h"
#include "../crt/crt_f_2.h"
#include "ai_check.h"
#include "../world/bits_of.h"
#include "mono_show.h"
#include "hud_draw_2.h"
#include "../data/game9.h"

// FUNCTION: HGSIM 0x100c03d8
void __cdecl Ai_AimAtKey(UnitPtr obj)
{
    float x;

    Unit_SetTargetKey(obj, (short)obj->partnerKey.u16);
    obj->control->at008.u32 = 0;
    x = Unit_HeadingError(obj);
    Ai_FireTick(obj, Bits_OfFloat(x));
}

// FUNCTION: HGSIM 0x100c0d9d
int __cdecl Ai_AimAndFire(UnitPtr obj, short value)
{
    float x;

    Unit_SetTargetKey(obj, value);
    x = Unit_HeadingError(obj);
    Ai_FireTick(obj, Bits_OfFloat(x));
    return 0;
}

// FUNCTION: HGSIM 0x100cbe13
void __cdecl Target_StepCurrent(uint32_t arg)
{
    Target_StepSelection((void *)(PTRTAB(g_playerSelf)), arg, 2);
}

// FUNCTION: HGSIM 0x100cbe3c
void __cdecl Target_StepCurrentAlt(uint32_t arg)
{
    Target_StepSelection((void *)(PTRTAB(g_playerSelf)), arg, 0x20008);
}
