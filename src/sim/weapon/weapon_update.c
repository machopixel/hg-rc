#include "../data/segment.h"
#include "../fx/palette_load.h"
#include "../data/modelobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../hud/weapon_muzzle.h"
#include "../fx/fx_move.h"
#include "../world/collide_segment.h"
#include "../gfx/lzw_add.h"
#include "../ai/segment_compute.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "weapon_fire.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/consts10.h"
#include "../data/records10.h"
#include "../util/segment_compute.h"
#include "../util/value_move_linear.h"
#include "weapon_muzzle.h"
#include "weapon_update.h"
static const float g_effectsK2000 = 2000.0f;  /* (was 0x1012bd38) */

// FUNCTION: HGSIM 0x100d6d6a
MdlPtr __cdecl Weapon_UpdateRange(UnitPtr obj)
{
    MdlPtr hit = 0;
    GearPtr block;
    Segment seg;
    uint16_t flags;
    float length;

    Value_MoveLinear(&obj->rangeNext);
    block = obj->gearRec;
    /* the original works out a record address from these two fields and never uses it; the reads are kept */
    (void)*(volatile u32a *)(GADDR(block, selectedSlot));
    (void)*(volatile u32a *)(GADDR(block, slots));
    Weapon_MuzzleRay(obj, &seg);
    if (Collide_SegmentCells(&seg, &hit, obj->number.s32) != 0 && hit != 0) {
        flags = hit->flags2;
        if ((flags & 0x100) != 0 || (flags & 0x200) != 0) {
            length = Segment_Length(&seg);
            obj->rangeNext.current = (int32_t)(length > g_effectsK2000 ? (uint32_t)W8z_Ftol((double)length) : 0x7d0u);
            if (obj->number.u32 == g_playerSelf)
                g_lookObject = hit;
        }
    }
    obj->range.target = obj->rangeNext.current;
    Value_MoveLinear(&obj->range);
    return hit;
}
