#include "../ai/ai_entry.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../ai/unit_can_2.h"
#include "../ai/ai_check.h"
#include "../ai/ai_set.h"
#include "../ai/entry_farther.h"
#include "../ai/mono_show.h"
#include "../ai/image_load.h"
#include "../ai/image_free.h"
#include "../ai/entry_nearest.h"
#include "../world/str_compare.h"
#include "../ai/ai_defs.h"
#include "../world/bits_of.h"
#include "../ai/ai_fire.h"
#include "../ai/entry_collect.h"
#include "../ai/ai_state.h"
#include "../hud/hud_draw_7.h"
#include "../ai/ai_state_2.h"
#include "../data/states.h"
#include "../data/sim9.h"
#include "../data/strings9.h"
#include "vec_bearing.h"
#include "vec_to.h"

/* The bits of a float (the originals store float results and pass them on as dwords). */
static uint32_t W6h_Bits(float f)
{
    union {
        float f;
        uint32_t u;
    } v;

    v.f = f;
    return v.u;
}

/* The common end of Unit_BearingToObj and Vec_BearingDiff: the direction of the difference vector against obj[0x68]. */
static int W6h_TurnSide(UnitPtr obj, float dx, float dy, float dz)
{
    float a, b, c, d;
    double diff;
    float side;

    Vec_ToAngles(Float_OfBits(W6h_Bits(dx)), Float_OfBits(W6h_Bits(dy)), Float_OfBits(W6h_Bits(dz)), &a, &b, &c, &d);
    diff = (double)a - (double)obj->heading.f32;
    side = (float)diff;
    /* the first compare is on the unrounded difference, the second on the stored float */
    if (diff > (double)g_state180)
        side = (float)((double)side - (double)g_state360);
    else if (!((double)side >= (double)g_stateMinus180))
        side = (float)((double)side + (double)g_state360);
    return (W6h_Bits(side) & 0x80000000u) != 0 ? 1 : -1;
}

// FUNCTION: HGSIM 0x100c3419
int __cdecl Vec_BearingDiff(UnitPtr obj, float x1, float y1, float z1, float x2, float y2, float z2)
{
    float dx = (float)((double)x1 - (double)x2);
    float dy = (float)((double)y1 - (double)y2);
    float dz = (float)((double)z1 - (double)z2);

    return W6h_TurnSide(obj, dx, dy, dz);
}
