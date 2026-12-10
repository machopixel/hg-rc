#include "../world/collide_segment.h"
#include "../data/modelobject.h"
#include "../data/matchstats.h"
#include "../data/units.h"
#include "../data/targetrecord.h"
#include "../hud/hudobj_set.h"
#include "../world/slot_delete.h"
#include "../world/node_delete.h"
#include "../fx/shot_unwatch.h"
#include "../files/res_collect.h"
#include "../world/debris_find.h"
#include "../world/collide_nearest.h"
#include "../world/obj_bounds.h"
#include "../gear/sound_pan.h"
#include "../world/entry_find.h"
#include "../misc/fns_1004.h"
#include "../world/hud_shake.h"
#include "../weapon/gear_explode.h"
#include "../net/hud_save.h"
#include "../gear/gear_defs.h"
#include "../world/node_clear.h"
#include "../fx/node_set.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "target_mark.h"
#include "../files/crt_str.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
#include "unit_pick.h"
#include "../world/node_hide.h"
#include "../world/grid_tree.h"
#include "../gear/gear_100a.h"
#include "../hud/cache_load.h"
#include "../world/keyboard_flush.h"
#include "../data/collide.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/menu.h"
#include "../data/radio.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "group_leader_3.h"
#include "target_destroyed.h"
#include "../misc/misc_stubs.h"
#include "../world/sceneobj_link_2.h"

// FUNCTION: HGSIM 0x1002597b
void __cdecl Target_Destroyed(int index)
{
    TargetRecord *rec = TGT_AT(index);
    MdlPtr cur = g_lookObject;

    if (cur != 0 && (cur->flags2 & 0x200) != 0 && (uint32_t)cur->level == (uint32_t)index)
        g_lookObject = 0;
    if (rec->flags.s16 & 4)
        return;
    if (((int32_t)g_shotHitter) >= 0) {
        if (g_shotHitter == g_playerSelf) {
            switch (Target_SideOf(index)) {
            case 0:
                STATS->at011 += 1;
                break;
            case 2:
                STATS->at00f += 1;
                break;
            case 1:
                STATS->at00d += 1;
                break;
            }
        }
        if ((PTRTAB(g_shotHitter))->group.u32 == (PTRTAB(g_playerSelf))->group.u32) {
            switch (Target_SideOf(index)) {
            case 0:
                STATS->at02a += 1;
                break;
            case 2:
                STATS->at028 += 1;
                break;
            case 1:
                STATS->at026 += 1;
                break;
            }
        }
    }
    if (rec->flags.s16 & 0x40)
        Gear_EjectNotify();
    SceneObj_LinkRecords(rec);
}
