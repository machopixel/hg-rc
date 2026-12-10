#include "../weapon/shot_add.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../util/hudobj_init.h"
#include "../world/obj_floor.h"
#include "../weapon/cache_use.h"
#include "../world/obj_bounds.h"
#include "../world/collide_segment.h"
#include "../world/model_get.h"
#include "../ai/unit_pick.h"
#include "../gear/gear_defer.h"
#include "../files/input_free.h"
#include "../ai/debug_file.h"
#include "../fx/vec_length.h"
#include "../world/node_next.h"
#include "../world/node_world.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "../debug/fns.h"
#include "../weapon/weapon_set.h"
#include "../world/look_alloc.h"
#include "../fx/fx_move.h"
#include "../weapon/weapon_check.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../world/cache_dump.h"
#include "../weapon/shot_step.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_step_2.h"
#include "../gear/obj_tree.h"
#include "../world/keyboard_flush.h"
#include "../fx/palette_load.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/radio.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/crt9.h"
#include "../data/records9.h"
#include "radio_call.h"
#include "radio_pick.h"
#include "radio_play.h"

// FUNCTION: HGSIM 0x10020256
void __cdecl Radio_Call(int32_t kind, int32_t index)
{
    uint8_t *a, *b;

    if (index < 0)
        return;
    if (kind == -1 || kind >= 0xd)
        return;
    a = index != -1 ? (uint8_t *)g_radioCalls + (uint32_t)index * sizeof(RadioRecord) : 0;
    b = (uint8_t *)&g_radioCalls[4] + (uint32_t)kind * sizeof(RadioRecord);   /* 1.2 (0x10017566): after its zero record 3 */
    switch (kind) {
    case 1:
        Radio_PickVoice(index, 2);
        break;
    case 2:
        Radio_PickVoice(index, 7);
        break;
    case 3:
        Radio_PickVoice(index, 3);
        break;
    case 4:
        Radio_PickVoice(index, 5);
        break;
    case 5:
        Radio_PickVoice(index, 6);
        break;
    case 7:
        break;
    case 8:
    case 9:
        Radio_PickVoice(index, 4);
        break;
    case 10:
        Radio_PickVoice(index, 1);
        break;
    case 11:
        Radio_PickVoice(index, 9);
        break;
    case 12:
        Radio_PickVoice(index, 8);
        break;
    default:    /* kind 6 and kinds below 1 */
        Radio_Queue(a, b, -1);
        break;
    }
}
