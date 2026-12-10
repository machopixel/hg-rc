#include "../sound/menu_set.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/util.h"
#include "../util/access.h"
#include "unit_can.h"
#include "../misc/fns_1004.h"
#include "../misc/group_for.h"
#include "../debug/model_add.h"
#include "../net/net_send.h"
#include "../view/view.h"
#include "../world/bits_of.h"
#include "../debug/unit_handle.h"
#include "audio_get.h"
#include "group_give.h"
#include "../world/collide_segment.h"
#include "../weapon/shot_add.h"
#include "../data/mono.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/records10.h"
#include "group_for.h"
#include "group_leader_3.h"
#include "group_try.h"
#include "target_flags.h"
#include "../sound/radio_call.h"

// FUNCTION: HGSIM 0x1001393e
int __cdecl Group_TryKey(UnitPtr obj, uint16_t value, uint16_t unused)
{
    uint32_t last;
    uint16_t result = value;

    (void)unused;
    if (Group_KeyAllowed(obj->group.u32, value, 2) == 0) {
        result = 0;
        last = 0;
    } else {
        last = (uint32_t)Group_Leader((int)obj->group.u32);
        if ((int32_t)last == ((s32a)g_playerSelf))
        {
            Radio_Call(4, (int32_t)obj->slot.u32);
            last = 0;   /* the void callee's leftover eax filled only the high word, which the one caller (the
                           action-kind table 0x10130e98, read as int16_t) never reads */
        }
    }
    return (int)((last & 0xffff0000u) | result);
}

// FUNCTION: HGSIM 0x10013999
void __cdecl Ai_StopUnit(UnitPtr obj, int16_t unused)
{
    (void)unused;
    obj->control->at008.u32 = 0;
    obj->targetRange.u32 = 0;
    if (Unit_IsVehicleKind((int32_t)obj->kind.u32) != 0) {
        if (obj->orderState.s16 != 0)
            Unit_RestoreSpeed(obj);
        else
            Unit_SetSpeed(obj, Bits_OfFloat(4000.0f));
    }
}

// FUNCTION: HGSIM 0x10016d83
void __cdecl Group_Order(int kind, const uint16_t *words)
{
    if (g_netActive != 0)
        Net_SendGroupOrder(kind, words);
    if (words != 0 && (int16_t)words[0] != 0) {
        if ((int16_t)words[0] == 7)
            Group_GiveOrder(kind, (uint32_t)(words[1]));
    } else {
        Group_ApplySelection(kind);
    }
}
