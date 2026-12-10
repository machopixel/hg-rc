#include "../world/obj_bounds.h"
#include "../data/gameconfig.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../data/units.h"
#include "../ai/gearcalls.h"
#include "../util/hudobj_init.h"
#include "../fx/shot_unwatch.h"
#include "../ai/unit_alloc.h"
#include "../weapon/obj_box.h"
#include "../misc/fx_spawn.h"
#include "../weapon/cache_use.h"
#include "../world/obj_ray.h"
#include "../gear/animplayer_release.h"
#include "../world/light_free.h"
#include "../fx/vec_length.h"
#include "../world/node_world.h"
#include "../world/node_set_2.h"
#include "../world/sceneobj_all.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_add.h"
#include "../world/collide_segment.h"
#include "../ai/unit_clear.h"
#include "../view/view_reset.h"
#include "../world/node_set_3.h"
#include "../world/keyboard_flush.h"
#include "../fx/palette_load.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/debris.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "hudobj.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "cockpit_begin.h"
#include "../misc/hudobj.h"

// FUNCTION: HGSIM 0x1002c63a
int __cdecl Cockpit_Begin(void)
{
    int i;

    if (GAMECFG->at009 != 0 || g_netActive == 0)
        View_ResetMode();
    for (i = 0; i < 0x1e; i++) {
        HudPtr obj = HUD_PANEL(i);

        if (obj->method108 != 0)
            HudObj_Method108(HUD_PANEL(i));
        Hg_HeapFree(g_heapCurrent, 1, HUD_PANEL(i));
    }
    AnimPlayer_ReleaseOne(-1);
    return Hg_HeapFree(g_heapCurrent, 1, (void *)g_radarImage.block);
}
