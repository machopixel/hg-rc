#include "hud_draw.h"
#include "../data/targetrecord.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../view/mat3x4_invert.h"
#include "../world/node_world.h"
#include "../debug/fns.h"
#include "array_clear.h"
#include "../data/states.h"
#include "../data/debris.h"
#include "../data/state9.h"
#include "../world/fields.h"
#include "../world/sceneobj_value2c.h"

typedef union {
    float f;
    uint32_t u;
} W12Bits;

/* One offset of part, as float bits: 0 when it equals [g_stateZero] (or is NaN: fcomp's equal flag), scale (its bits
 * copied, as the original moves them) when its bits are 1.0, else scale / it. */
static uint32_t W12_Offset(int16_t part, int z, uint32_t scale)
{
    const SideWord *w = z ? &Side_Offset(part)->z : &Side_Offset(part)->x;
    float v = w->f;
    W12Bits s, q;

    if (!(v < g_stateZero) && !(v > g_stateZero))
        return 0;
    if (w->u == 0x3f800000u)
        return scale;
    s.u = scale;
    q.f = (float)((double)s.f / (double)v);
    return q.u;
}

static float W12_Float(uint32_t bits)
{
    W12Bits b;

    b.u = bits;
    return b.f;
}

// FUNCTION: HGSIM 0x100c0158
void __cdecl Target_Position(uint32_t sel, int16_t part, float *x, float *y, uint32_t *out, uint32_t scale)
{
    float zero = 0.0f;
    uint32_t index = sel & 0xff;
    NodePtr node = 0; /* start value for other kinds */

    if ((sel & 0xf00) == 0x200) {
        *out = UNIT(index)->heading.u32;
        node = UNIT(index)->node;
    } else if ((sel & 0xf00) == 0x400) {
        uint32_t obj = TGT_AT(index)->object.u32;

        node = SceneObj_Value2c((int)obj);
        if (node == 0) {
            SceneObj_GetPosition((int)obj, (uint32_t *)x, out, (uint32_t *)y);
            *out = 0;
            *x = (float)((double)*x + (double)W12_Float(W12_Offset(part, 0, scale)));
            *y = (float)((double)*y + (double)W12_Float(W12_Offset(part, 1, scale)));
            return;
        }
    }
    *(uint32_t *)x = W12_Offset(part, 0, scale);
    *(uint32_t *)y = W12_Offset(part, 1, scale);
    Mat3x4_TransformPoint((const float *)Node_WorldMatrix(NPTR(node)), x, &zero, y);
}