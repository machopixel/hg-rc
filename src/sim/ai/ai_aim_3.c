#include "ai_aim.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "fns_100c.h"
#include "mono_show.h"
#include "image_load.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "audio_mission.h"
#include "../data/states.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../data/sim9.h"

typedef float HG_MAY_ALIAS w5b_f32;

/* The C library's _ftol: truncation toward zero to 64 bits, of which the low 32 are used. */
static int32_t Ftol(double value)
{
    return (int32_t)(int64_t)value;
}

/* The 32 bits of the float result of Unit_HeadingError, which the original stores and passes on as a dword. */
static uint32_t Angle(UnitPtr obj)
{
    float value = Unit_HeadingError(obj);

    return *(u32a *)&value;
}

// FUNCTION: HGSIM 0x100c0558
void __cdecl Ai_StanceStep(UnitPtr obj)
{
    Unit_SetStraffe(obj, obj->orderStep.s32);
    Unit_SetTargetKey(obj, (short)((int16_t)obj->partnerKey.u16));
    Ai_FireTick(obj, Angle(obj));
    if (obj->orderTimer.s32 < ((s32a)g_simTime))
        Unit_SetStraffe(obj, 2);
}

// FUNCTION: HGSIM 0x100c3892
int __cdecl Ai_ClimbAllowed(UnitPtr obj, int limit)
{
    GearPtr block = obj->gearRec;

    if (block->at510.s32 >= 6 && SIM_FABS((double)block->at540.f32) >= (double)g_stateTiny
        && Ftol((double)block->throttle.f32) < limit)
        return 1;
    return 0;
}
