#include "../hud/hud_draw_9.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "gear_close.h"
#include "../hud/hud_radar.h"
#include "sound_pan.h"
#include "../ai/image_free.h"
#include "../world/collide_nearest.h"
#include "../world/obj_bounds.h"
#include "../ai/entry_collect.h"
#include "gear_defs.h"
#include "../fx/vec_length.h"
#include "../world/node_next.h"
#include "../files/draw_alloc.h"
#include "../world/node_set_2.h"
#include "../world/node_turn.h"
#include "../ai/target_step.h"
#include "../ai/ai_entry.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "flashtext_start.h"
#include "../weapon/damage_part.h"
#include "../ai/hud_draw.h"
#include "../data/keys.h"
#include "../data/range.h"
#include "../data/view.h"
#include "../data/collide.h"
#include "../data/readout.h"
#include "../data/consts9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../fx/debris_alloc.h"
#include "../fx/debris_launch.h"
#include "gear_break.h"
#include "../misc/flashtext_start.h"
#include "../misc/misc_stubs.h"
#include "../sound/sound_pan.h"
#include "../util/vec_length.h"
#include "../world/node_first.h"
#include "../world/obj_tree_3.h"
#include "../world/world_cells.h"
static const char g_soundAfxhdsat[12] = "AFXHDSAT";  /* "AFXHDSAT": a newly marked entry (Gear_NavMarks) (was 0x101452d4) */

// FUNCTION: HGSIM 0x10069c90
void __cdecl Gear_NavMarks(GearPtr s)
{
    uint32_t k, first;
    UnitPtr obj;

    if (s->turretMode.u32 == 0 || s->atc35 == 0)
        return;
    if (s->turretMode.u32 == 1) {
        obj = s->unit;
        if (!(obj->navSelection.u32 & 0x100) || (obj->navSelection.u32 & 0x1000) != 0) {
            Target_Step(s->unit, 0, 0);
            k = (s->unit)->navSelection.u32 & 0xff;
            first = k;
            while ((int16_t)g_nav.points[k].flags & 0x20) {
                Target_Step(s->unit, 1, 0);
                k = (s->unit)->navSelection.u32 & 0xff;
                if (k == first) {
                    (s->unit)->navSelection.u32 |= 0x1000;
                    return;
                }
            }
        }
        if ((s->unit)->navSelection.u32 & 0x100) {
            k = (s->unit)->navSelection.u32 & 0xff;
            first = k;
            if (!((double)g_navAnswer.distance >= (double)g_nav.points[k].radius) &&
                (s->unit)->number.u32 == g_playerSelf) {
                if (!((int16_t)g_nav.points[k].flags & 0x20)) {
                    g_nav.points[k].flags |= 0x20;
                    g_nav.points[k].sides |= (uint16_t)(1u << ((s->unit)->group.u32 & 31));
                    if ((int16_t)g_nav.points[k].flags & 0x40)
                        Gear_EjectNotify();
                    Sound_PlayNamedSlot(g_soundAfxhdsat, 0xfffff63cu, 0, 5, 0x50);
                }
                Target_Step(s->unit, 1, 0);
                if ((int32_t)((s->unit)->navSelection.u32 & 0xff) < (int32_t)first) {
                    s->turretMode.u32 = 0;
                    (s->unit)->navSelection.u32 |= 0x1000;
                    ((s->unit)->control)->at008.u32 = 0;
                    ((s->unit)->control)->at025 = 1;
                    return;
                }
            }
        }
    }
    if (Unit_ContactTest(s->unit) == 0) {
        Nav_KeepOrDrop(s->unit);
        Ai_HeadingSpeed(s->unit);
        obj = s->unit;
        if (obj->orderValue.u32 == 1) {
            obj->control->at008.u32 = obj->orderStep.u32;
            (s->unit)->orderValue.u32 = 0;
        }
        (s->unit)->orderStep.u32 = ((s->unit)->control)->at008.u32;
    } else {
        (s->unit)->orderValue.u32 = 1;
    }
}
