#include "../world/collide_segment.h"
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
#include "../ai/target_mark.h"
#include "../files/crt_str.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../files/crt_f.h"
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
#include "radio_pick.h"
#include "radio_play.h"

// FUNCTION: HGSIM 0x100200d1
// FUNCTION: HGSIM12 0x100173e1
void __cdecl Radio_PickVoice(int a, int b)
{
    uint8_t *first = 0, *second = 0;
    int32_t n;

    /* 1.2 (0x100173e1): banks 0..4 (bank 3's sound index (g_radioSpeakers[2]) is never set, -1, in 1.0 and 1.2 alike) */
    if (a <= -1 || a > 4 || b < 0 || b >= 0xa)
        return;
    if (a == 0) {
        n = g_radioSpeakers[0].bank;
        if (n >= 0) {
            if (b == 0) {
                first = (uint8_t *)&g_radioBanks[n][(uint32_t)b + g_radioSpeakers[0].alternate];
                g_radioSpeakers[0].alternate = g_radioSpeakers[0].alternate == 0;
            } else {
                first = (uint8_t *)&g_radioBanks[n][b];
            }
        }
        n = g_radioSpeakers[1].bank;
        if (n >= 0) {
            if (b == 0) {
                second = (uint8_t *)&g_radioBanks[n][(uint32_t)b + g_radioSpeakers[1].alternate];
                g_radioSpeakers[1].alternate = g_radioSpeakers[1].alternate == 0;
            } else {
                second = (uint8_t *)&g_radioBanks[n][b];
            }
        }
    } else {
        n = g_radioSpeakers[a - 1].bank;
        if (n >= 0) {
            if (b == 0) {
                first = (uint8_t *)&g_radioBanks[n][(uint32_t)b + g_radioSpeakers[a - 1].alternate];
                g_radioSpeakers[a - 1].alternate = g_radioSpeakers[a - 1].alternate == 0;
            } else {
                first = (uint8_t *)&g_radioBanks[n][b];
            }
        }
        second = 0;
    }
    if (first != 0 || second != 0)
        Radio_Queue(first, second, (int32_t)(-1));
}
