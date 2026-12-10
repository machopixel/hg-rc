#include "../gfx/resource_load.h"
#include "../data/gearparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../view/camera_ground.h"
#include "../view/camera_mode.h"
#include "../misc/fns.h"
#include "net_dp.h"
#include "../world/node_set_3.h"
#include "../world/str_compare.h"
#include "net_send.h"
#include "../ai/unit_pick.h"
#include "../hud/hud_draw_9.h"
#include "../weapon/damage_part.h"
#include "../data/camera.h"
#include "../data/input.h"
#include "../world/bits_of.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../crt/str_compare.h"
#include "../gear/gear_on.h"
#include "net_object.h"
#include "net_on_7.h"

// FUNCTION: HGSIM 0x100410ff
void __cdecl Net_OnPacket(const uint8_t *packet)
{
    UnitPtr obj;

    if (g_w34NetOver != 0)          /* 1.2 (0x10034d99): ignored once the game is over */
        return;

    if (S16(packet, 3) != 0x4200) {
        obj = PTRTAB(U8(packet, 3));
        if (obj == 0 || obj->driver.u32 != 3)
            return;
        if (obj->owner.u32 != g_playerSelf) {
            Mem_Move(g_netMsgOR, packet, 8);
            if (obj->owner.s32 >= 0) {
                uint32_t i = (uint32_t)Net_PlayerOfObject(obj->owner.u32);

                Net_DpSend_1007e950(g_netGame->keys[i], g_netMsgOR, 8, 1);
            } else {
                Net_DpSend_1007e950(g_netHostKey, g_netMsgOR, 8, 1);
            }
            return;
        }
    }
    /* 1.2 (0x10034e70) pushed the three words in registers with leftover upper halves; Group_StartAction
       (0x1000eec9) reads them only as words */
    Group_StartAction((void *)(PTRTAB(U8(packet, 2))), (int16_t)U16(packet, 3), (int16_t)U8(packet, 5), (int16_t)U16(packet, 6));
}

// FUNCTION: HGSIM 0x10040191
// FUNCTION: HGSIM12 0x10033a8a
void __cdecl Net_OnKilled(const uint8_t *packet)
{
    uint32_t who = U8(packet, 2);
    PartPtr entry; GearPtr state;
    UnitPtr obj;
    int32_t i;

    if (g_w34NetOver != 0)          /* 1.2 (0x10033a8a): ignored once the game is over */
        return;
    if (PTRTAB(who) == 0)
        return;
    if (g_playerSelf == who)
        return;
    if ((UNIT(who)->driver.u32 == 3 && UNIT(who)->owner.u32 == g_playerSelf) || !((int32_t)who < g_unitCount))
        return;
    obj = PTRTAB(who);
    state = obj->gearRec;
    if ((obj->flags.s16 & 2) != 0 || (obj->flags.s16 & 4) != 0)
        return;
    obj->effectNumber.u32 = U16(packet, 3);
    for (i = 0; i < 0x11; i++) {
        uint32_t level = U8(packet, 5 + i) & 0xf;
        double q;
        float qf;

        entry = PART_AT(state->parts, (uint32_t)i);
        /* 1.2 (0x10033a8a) still works out (15 - level) * the part's +0x38 / 3 into a local, and stores it nowhere:
           a remote unit's part values no longer follow this message; only a part reported destroyed is zeroed */
        (void)q;
        (void)qf;
        g_net10Row[obj->number.u32][5 + i] = U8(packet, 5 + i);
        Node_SetLevel((state->unit)->node, (int)level, (uint32_t)i + 1);
        if ((U8(packet, 5 + i) & 0x10) != 0 && (entry->at036.s16 & 0x2000) == 0) {
            W7M_F(PADDR(entry, at008), 0) = 0.0f;         /* 1.2: the destroyed part's value */
            Gear_OnPartEvent((int16_t)obj->effectNumber.u32, state, i + 1);
            if (i == 1) {                   /* 1.2: the second part gone marks the unit */
                g_net10Mark[obj->number.u32] = 1;
                W7M_F(PADDR(entry, at008), 0) = 0.0f;
            }
        }
    }
}
