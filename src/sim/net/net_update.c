#include "net_update.h"
#include "../data/gameconfig.h"
#include "../data/gearparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "gearword_pack.h"
#include "net_send.h"
#include "../ai/unit_pick.h"
#include "net_process.h"
#include "hud_save.h"
#include "net_dp.h"
#include "../fx/node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/str_compare.h"
#include "../files/crt_f.h"
#include "../util/access.h"
#include "../util/x87_less.h"
#include "gear_respawn.h"
#include "../data/netgame.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "../gear/gear_respawn.h"
#include "../hud/hud_save.h"
#include "../world/node_set_3.h"

#define SELF g_playerSelf
#define LIST_COUNT g_netGame->playerCount
#define LIST_ID(i) g_netGame->players[(uint32_t)(i)].object

static const char kNetTc[4] = "TC";

/* 1.2 (0x100343b5, new): "TC", the computer gear `index` handed to the player `to` (0xef bytes: the gear, its
   controller, the new one, its state (Net_PackUnitOrders) and its 17 part records (Net_PackDamage) from +0x23); the
   gear's controller becomes `to` */
// FUNCTION: HGSIM12 0x100343b5
void __cdecl Net_SendUnitParts(int index, uint8_t to)
{
    UnitPtr e = PTRTAB(index);
    uint8_t *buf = g_netMsgTC;

    if (e == 0 || e->driver.u32 != 3)
        return;
    Mem_Move(buf, kNetTc, 2);
    buf[2] = (uint8_t)index;
    buf[3] = e->owner.u8;
    buf[4] = to;
    Net_PackUnitOrders(buf + 5, e);
    Net_PackDamage(buf + 0x23, e);
    e->owner.u32 = buf[4];
    Net_DpSend_1007e920(buf, 0xef, 1);
}

/* 1.2 (0x10036590, new): the host hands the computer gear `index` to the next free player of the list (no +0x160
   mark, state 0 or 1), round robin over [0x1015ec78]: itself (Net_SendClaim) or another ("TC") */
// FUNCTION: HGSIM12 0x10036590
void __cdecl Net_HandOver(int index)
{
    for (;;) {
        UnitPtr e = PTRTAB(LIST_ID(g_netHandoverNext));

        if (e->at160 == 0 && (e->driver.u32 == 0 || e->driver.u32 == 1))
            break;
        g_netHandoverNext += 1;
        if ((*(int32_t *)&g_netHandoverNext) >= LIST_COUNT)
            g_netHandoverNext = 0;
    }
    if (LIST_ID(g_netHandoverNext) == SELF) {
        Net_SendClaim(index);
    } else {
        Net_SendStateMessage(index, 1);
        Net_SendUnitParts(index, (uint8_t)LIST_ID(g_netHandoverNext));
    }
    g_netHandoverNext += 1;
    if ((*(int32_t *)&g_netHandoverNext) >= LIST_COUNT)
        g_netHandoverNext = 0;
}

/* 1.2 (0x100362d2, new): the local player's computer gear `index` is destroyed (+0x1c flags 2 / 4 or state 4 / 5):
   marked down, the kill text once, and with respawns left (config byte +8, the gear's count) a revival: asked of
   the host (Net_SendToHost) or, on the host, done here with "'%s' resurrected." */
// FUNCTION: HGSIM12 0x100362d2
void __cdecl Net_GearDestroyed(int index)
{
    UnitPtr e = PTRTAB(index);
    char text[0x50];
    int16_t killer;

    if (e == 0 || e->driver.u32 != 3 || e->owner.u32 != SELF || e->at164 != 0)
        return;
    e->flags.u16 |= 2;
    e->gearRec->mode.u32 |= 4;
    if (g_net10Mark[e->number.u32] == 0) {
        killer = (int16_t)e->effectNumber.u32;
        if (killer < 0 || killer > 9 || killer >= g_unitCount)
            Crt_SPrintf(text, g_netFmtNameText8, (const char *)UADDR(e, name), g_text.destroyed);
        else if (killer == e->number.s32)
            Crt_SPrintf(text, g_netFmtNameText7, (const char *)UADDR(e, name), g_text.destroyed);
        else
            Crt_SPrintf(text, g_netFmtNameTextName2, (const char *)UADDR(e, name), g_text.destroyedBy,
                        (const char *)UADDR(PTRTAB(killer), name));
        Hud_ShowMessage(text, (g_statusText), 0x712, 0x50);
        g_net10Mark[e->number.u32] = 1;
    }
    if (GAMECFG->regenerate != 0 && *e->at168 != 0) {
        Net_SendStateMessage((int)e->number.u32, 1);
        if (g_netRole == 2) {
            Net_SendToHost((int)e->number.u32);
            e->at164 = 1;
        } else {
            Gear_Respawn((int)e->number.u32, 0, 0, 0);
            Node_RelinkMovedTree(e->node);
            Node_RelinkCellsTree(e->node);
            Node_Update(e->node);
            e->flags.u16 = (uint16_t)(e->flags.u16 & 0xb7ff);
            Crt_SPrintf(text, g_netFmtResurrected2, (const char *)UADDR(e, name));
            Hud_ShowMessage(text, (g_statusText), 0x712, 0x50);
            g_net10Mark[e->number.u32] = 0;
            Net_SendClaim((int)e->number.u32);
            *e->at168 = (uint8_t)(*e->at168 - 1);
        }
    }
}

/* 1.2 (0x100360c4, rewritten): every state-3 (computer) gear: the local player's send their state on the timer; the
   host hands on those whose controller is gone; the local player's destroyed ones (Net_GearDestroyed); an intact one
   chasing another player's own gear (+0xf0 0x2nn) is handed to that player ("TC" with its parts) */
// FUNCTION: HGSIM 0x1004227f
// FUNCTION: HGSIM12 0x100360c4
void __cdecl Net_UpdatePlayers(void)
{
    int due = (int32_t)(g_realTime - g_netNextHandover) >= 0;
    int i;

    if (due)
        g_netNextHandover = g_realTime + g_netResendTicks;
    for (i = 0; i < g_unitCount; i++) {
        UnitPtr e = PTRTAB(i);
        GearPtr gear = e->gearRec;        /* (read before the test below, as 1.2 does) */
        uint32_t target;

        if (e == 0 || e->driver.u32 != 3)
            continue;
        if (e->owner.u32 == SELF && due) {
            Net_SendStateMessage(i, 0);
            Net_SendWeapons(i);
            Net_SendUnitOrders(i);
        }
        if (g_netRole == 1 && (e->owner.s32 < 0 || UNIT(e->owner.s32)->at160 != 0))
            Net_HandOver(i);
        if (e->owner.u32 != SELF)
            continue;
        if ((e->flags.u16 & 2) != 0 || (e->flags.u16 & 4) != 0 || gear->mode.u32 == 4 || gear->mode.u32 == 5)
            Net_GearDestroyed(i);
        target = e->selection.u32 & 0xff;
        if ((gear->mode.u32 & 2) != 0 && 1e-07f <= (PART_AT(gear->parts, 1))->at008.f32 && (e->selection.u32 & 0xf00) == 0x200 &&
            target != SELF && UNIT(target)->driver.u32 == 1 && UNIT(target)->at160 == 0) {
            Net_SendStateMessage(i, 1);
            Net_SendUnitParts(i, (uint8_t)target);
        }
    }
}
