#include "../world/wtb_set_2.h"
#include "../ai/ai_defs.h"
#include "../data/wtb.h"
#include "../data/worldconst.h"
#include "wtb_set_2.h"
static const float g_worldTiny = 1.00000001e-07f;  /* (was 0x1012bdc4) */

/* value, or 1.0f when its fabs is below the float at 0x1012bdc4 (or NaN); as raw bits. */
static uint32_t W6h_NotTiny(float value)
{
    union {
        float f;
        uint32_t u;
    } v;

    if (!(W6H_FABS_E((double)value) >= (double)g_worldTiny))
        return 0x3f800000;
    v.f = value;
    return v.u;
}

// FUNCTION: HGSIM 0x100e2776
void __cdecl Wtb_SetScale(float x, float y, float z)
{
    g_wtb.scale[0].u = W6h_NotTiny(x);
    g_wtb.scale[1].u = W6h_NotTiny(y);
    g_wtb.scale[2].u = W6h_NotTiny(z);
}
