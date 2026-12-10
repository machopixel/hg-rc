#include "../util/vec_normalise.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../world/bits_of.h"
#include "../gear/obj_tree.h"
#include "../crt/hg_rest.h"
#include "../weapon/damage_part.h"
#include "../data/range.h"
#include "../data/consts9.h"
#include "../data/consts10.h"
#include "../data/strings10.h"
#include "unit_set_8.h"
static const double g_viewK360 = 360.0;  /* (was 0x1012b668) */

// FUNCTION: HGSIM 0x10069f68
void __cdecl Unit_SetTurretAim(GearPtr obj)
{
    double sum;
    float result;

    if (obj->turretMode.s32 == 1)
        return;
    sum = (double)(obj->unit)->heading.f32 + (double)obj->ramp04.value.f32;
    result = (float)W5A_FMOD(W5A_FMOD(sum, 360.0) + g_viewK360, 360.0);
    (obj->unit)->at110.f32 = result;
}
