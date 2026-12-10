#include "../data/segment.h"
#include "../ai/sight_has.h"
#include "../data/modelobject.h"
#include "../data/units.h"
#include "../sound/mono_show.h"
#include "../world/collide_nearest.h"
#include "../world/collide_segment.h"
#include "../ai/segment_compute.h"
#include "../ai/ai_entry.h"
#include "../ai/ai_state_2.h"
#include "../hud/weapon_muzzle.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../data/sight.h"
#include "sight_has.h"
#include "../util/segment_compute.h"
#include "../weapon/weapon_muzzle.h"
#include "../util/vec_to.h"


// FUNCTION: HGSIM 0x1000aa9e
int __cdecl Sight_HasClearShot(UnitPtr target, UnitPtr unit, int check)
{
    Segment seg;
    float yaw, range, unused18, unusedc, a;
    MdlPtr hit;
    uint32_t id;
    uint16_t kind;

    /* the original stores all three differences to one local: the z difference is left */
    Vec_ToAngles((float)((double)target->posZ.f32 - (double)unit->posZ.f32), g_w24AimDy, g_w24AimDz, &yaw, &range,
                 &unused18, &unusedc);
    a = (float)W8T_FMOD_1000((double)target->heading.f32 + (double)target->at074.f32 - (double)yaw +
                             (double)g_sight360, 360.0);
    if (check != 0 && !((double)a >= (double)g_sight270) && (double)a > (double)g_sight90)
        return 0;
    Weapon_MuzzleRay(target, &seg);
    Segment_PointAt(&seg, range);
    hit = 0;
    if (Collide_SegmentCells(&seg, &hit, (int)target->number.u32) != 0 || Unit_FindNearby(&seg, &hit, target->number.u32, 1) != 0) {
        if (hit != 0) {
            kind = hit->flags2;
            id = unit->number.u32 | 0x200u;
            if ((kind & 0x100) != 0)
                return hit->level == (id & 0xff);
            if ((kind & 0x200) != 0 && (id & 0x400) != 0)
                return hit->level == (id & 0xff);
            return 0;
        }
    }
    return target->selection.u32 == (unit->number.u32 | 0x200u);
}
