#include "../ai/list_for.h"
#include "../world/bits_of.h"
#include "../util/util.h"
#include "../util/util_defs.h"
#include "../data/sight.h"
#include "../data/weapons.h"
#include "../data/debug.h"
#include "../data/records9.h"
#include "weapon_curve.h"
static const float g_sight45 = 45.0f;  /* (was 0x10111098) */

// FUNCTION: HGSIM 0x1000ca63
void __cdecl Weapon_CurveLookup(int kind, float value, float *out)
{
    int i;
    int count = ((int32_t)g_shotCurveCount);
    const WeaponCurve *rec = WCURVE_AT(0);

    for (i = 0; i < count; i++, rec++) {
        int slot;

        if ((uint32_t)kind != (uint32_t)rec->kind)
            continue;
        for (slot = 0; slot < 0x14; slot++) {
            if (X87_BELOW(rec->range[slot].f, value))
                continue;
            slot--;
            if (slot < 0)
                slot = 0;
            *out = rec->angle[slot].f;
            if (Weapon_Get((int32_t)(kind))->kind.u == 0x45) {
                *out = (float)((double)Rand_Mod(10) + (double)*out);
                if (X87_ABOVE(*out, g_sight45))
                    *out = Float_OfBits(0x42340000u);   /* 45.0 */
            }
            return;
        }
        slot--;
        *out = rec->angle[slot].f;
        return;
    }
    /* Not found: nothing. The original returned what its registers held (the count, or the address behind the
     * last record); no caller reads it. */
}
