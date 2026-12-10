#include "../data/segment.h"
#include "../sound/mono_show.h"
#include "../data/modelobject.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../ai/fns.h"
#include "../ai/ai_better.h"
#include "../ai/ai_pick.h"
#include "../ai/audio_mission.h"
#include "../ai/radio_expire.h"
#include "../world/collide_nearest.h"
#include "../world/collide_segment.h"
#include "../ai/segment_compute.h"
#include "../ai/ai_entry.h"
#include "../hud/weapon_muzzle.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../ai/ai_fire.h"
#include "../gear/obj_tree.h"
#include "../ai/ai_state_2.h"
#include "../data/sight.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../input/ctl_nudge.h"
#include "../input/ctl_nudge_2.h"
#include "sight_can.h"
#include "../util/math_atan.h"
#include "../util/segment_compute.h"
#include "../weapon/weapon_muzzle.h"
#include "../util/vec_to.h"


// FUNCTION: HGSIM 0x1000a6f0
int __cdecl Sight_CanSeeTarget(UnitPtr obj, int check)
{
    Segment seg;
    MdlPtr hit;
    float a = (float)W8T_FMOD_1000((double)obj->heading.f32 + (double)obj->at074.f32 - (double)obj->at0e8.f32 +
                                   (double)g_sight360, 360.0);
    uint16_t kind;
    uint32_t flags;

    if (check != 0 && !((double)a >= (double)g_sight270) && (double)a > (double)g_sight90)
        return 0;
    Weapon_MuzzleRay(obj, &seg);
    Segment_PointAt(&seg, obj->targetRange2.f32);
    hit = 0;
    if (Collide_SegmentCells(&seg, &hit, (int)obj->number.u32) == 0 && Unit_FindNearby(&seg, &hit, obj->number.u32, 1) == 0)
        return 1;
    if (hit == 0)
        return 1;
    kind = hit->flags2;
    flags = obj->selection.u32;
    if ((kind & 0x100) != 0 && (flags & 0x200) != 0)
        return hit->level == (flags & 0xff);
    if ((kind & 0x200) != 0 && (flags & 0x400) != 0)
        return hit->level == (flags & 0xff);
    return 0;
}
