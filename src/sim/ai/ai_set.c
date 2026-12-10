#include "ai_set.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../hud/hudobj_set_3.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../data/collide.h"
#include "../data/states.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
static const float g_state5 = 5.0f;  /* (was 0x1012bb1c) */

typedef float HG_MAY_ALIAS w5c_f32;
typedef double HG_MAY_ALIAS w5c_f64;

// FUNCTION: HGSIM 0x100c0379
int __cdecl Ai_SetTurnSpeed(UnitPtr obj, float f)
{
    int result = 0;

    if (SIM_FABS_C((double)f) > (double)g_state5) {
        w5c_f32 *p = (w5c_f32 *)(CADDR(obj->control, at008));

        result = 1;
        /* the compare sets "equal" for a NaN too */
        if (!(*p < g_stateZero || *p > g_stateZero))
            obj->control->at008.u32 = 0x3acccccd;
    }
    return result;
}
