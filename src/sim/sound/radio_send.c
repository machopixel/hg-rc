#include "../weapon/obj_box.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../fx/shot_unwatch.h"
#include "../world/collide_segment.h"
#include "../world/debris_find.h"
#include "../world/box_new.h"
#include "../world/grid_free.h"
#include "../world/grid_free_2.h"
#include "../util/access.h"
#include "../world/hg_heap.h"
#include "../ai/unit_pick.h"
#include "../world/node_hide.h"
#include "../world/obj_bounds.h"
#include "../data/radio.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "radio_play.h"
#include "radio_send.h"

// FUNCTION: HGSIM 0x100203cf
void __cdecl Radio_SendOrder(int a, int b)
{
    GearPtr sub = UNIT(((s32a)g_playerSelf))->gearRec;
    void *second;

    if (b == -1)
        second = 0;
    else
        second = (uint8_t *)g_radioOrders + sub->cockpitLayout.u32 * (4 * sizeof(RadioRecord)) + (uint32_t)b * sizeof(RadioRecord);
    Radio_Queue((uint8_t *)((uint8_t *)g_radioChatter + sub->cockpitLayout.u32 * (44 * sizeof(RadioRecord)) + (uint32_t)a * sizeof(RadioRecord)), (uint8_t *)(second), (int32_t)(-1));
}
