#include "unit_closing.h"
#include "../data/units.h"
#include "ai_defs.h"
#include "../data/sim9.h"

// FUNCTION: HGSIM 0x100c3725
float __cdecl Unit_ClosingRate(UnitPtr obj)
{
    float rate;

    if (((s32a)g_frameTime) == 0)
        return 0.0f;
    rate = (float)(((double)obj->at268.f32 - (double)obj->targetRange.f32) / (double)((s32a)g_frameTime));
    obj->at268.u32 = obj->targetRange.u32;
    return rate;
}
