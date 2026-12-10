#include "group_renumber.h"
#include "../data/gearblock.h"
#include "../ai/ai_fp.h"
#include "../data/pof.h"
#include "../data/consts10.h"

// FUNCTION: HGSIM 0x1005e295
void __cdecl Gear_ClampScaled(GearPtr obj, int max, int val)
{
    if (val < 1)
        val = 1;
    else if (val > max)
        val = max;

    if (obj->atbd3 & 0x10)
        val = (int)((uint32_t)val + (uint32_t)Render_Ftol((double)val * (*(d64a *)&g_scaleK0Point2)));
    else if (obj->atbd3 & 8)
        val = (int)((uint32_t)val + (uint32_t)Render_Ftol((double)val * (*(d64a *)&g_scaleK0Point15)));
    else if (obj->atbd3 & 4)
        val = (int)((uint32_t)val + (uint32_t)Render_Ftol((double)val * (*(d64a *)&g_scaleKTenth)));
    obj->at4d4.f32 = (float)((double)val * (double)g_pof47Point1744);

    if (obj->atbd3 & 0x20)
        obj->at60b.s32 = obj->at60b.s32 / 2;

    if (obj->atbcf & 8)
        obj->atbd7.u32 = obj->atbd7.u32 + 3;
    else if (obj->atbcf & 4)
        obj->atbd7.u32 = obj->atbd7.u32 + 2;
    else if (obj->atbcf & 2)
        obj->atbd7.u32 = obj->atbd7.u32 + 1;

    if (obj->atbd3 & 0x40)
        obj->atbe3.u32 = obj->atbe3.u32 + 1;
    if (obj->atbd3 & 0x80)
        obj->atbdf.u32 = obj->atbdf.u32 + 1;
}
