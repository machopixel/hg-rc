#include "../data/units.h"
#include "../data/resnode.h"
#include "../world/collide_segment.h"
#include "../data/targetrecord.h"
#include "../hud/hudobj_set.h"
#include "../world/slot_delete.h"
#include "../world/node_delete.h"
#include "../fx/shot_unwatch.h"
#include "res_collect.h"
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
#include "../ai/target_mark.h"
#include "crt_str.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "crt_f.h"
#include "../ai/unit_pick.h"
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
#include "../crt/crt_f_4.h"
#include "../debug/error_system.h"
#include "res_build.h"
#include "res_unlink.h"
#include "../gear/gear_control.h"
#include "../hud/hud_save.h"
#include "../misc/misc_misc_4.h"
static const char g_fmtFreeingBadItemTypeFmtSIdFmtI[40] = "Freeing bad item (type: %s  id: %i)\n";  /* Freeing bad item (type: %s  id: %i)\n (was 0x10135040) */
static const char g_chunkFmtFreeingBadItemTypeFmtSIdFmtI[40] = "Freeing bad item (type: %s  id: %i)\n";  /* Freeing bad item (type: %s  id: %i)\n (was 0x10135018) */

// FUNCTION: HGSIM 0x10027fb8
void __cdecl Res_FreeNode(ResNode *node)
{
    char name[8];
    char text[0x64];
    ResNode *prev;
    int32_t bucket;

    if (node == 0)
        return;
    node->lock.u16 = 0;
    Res_Unlink(node);
    name[4] = 0;
    U32(name, 0) = node->type;
    bucket = ((int32_t)node->id + (int8_t)name[0] + (int8_t)name[1] + (int8_t)name[2] + (int8_t)name[3]) % RES_BUCKETS;
    if ((void *)node == RES_CHAIN(bucket)) {
        RES_CHAIN(bucket) = node->hashNext;
    } else {
        for (prev = RES_CHAIN(bucket); prev != 0; prev = prev->hashNext) {
            if (prev->hashNext == 0 || prev->hashNext == (void *)node)
                break;
        }
        if (prev != 0 && prev->hashNext != 0) {
            prev->hashNext = (prev->hashNext)->hashNext;
        } else {
            Error_System(0x20, (const char *)((uint8_t *)g_chunkFmtFreeingBadItemTypeFmtSIdFmtI), name, (uint32_t)node->id);
            if ((void *)node == g_resItems.first)
                Res_CollectUnused();
            if (g_monoPresent != 0) {
                Crt_SPrintf(text, (const char *)((uint8_t *)g_fmtFreeingBadItemTypeFmtSIdFmtI), name, (uint32_t)node->id);
                Hud_ShowMessage(text, g_statusText, 0x712, 0x64);
            }
            return;
        }
    }
    Hg_HeapFree(g_heapCurrent, 1, node);
    g_resItems.count = g_resItems.count - 1;
}
