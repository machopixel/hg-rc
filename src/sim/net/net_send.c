#include <stdint.h>
#include "../data/gearparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../misc/fns.h"
#include "../hud/render_submit.h"
#include "../misc/fns_1004.h"
#include "net_dp.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../util/x87_less.h"
#include "net_send.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../ai/group_leader_3.h"
#include "../crt/str_compare.h"
#include "net_object.h"
static const char g_netTxDM[4] = "DM";  /* "DM" (was 0x1013ad64) */
static const char g_netTxCH[4] = "CH";  /* "CH" (was 0x1013ad4c) */
static const float g_netTiny = 1e-07f;  /* (was 0x10111534) */
static const float g_netThree = 3.0f;  /* (was 0x10111530) */

#define SELF g_playerSelf

// FUNCTION: HGSIM 0x1003fcdc
int __cdecl Net_SendChat(int target, const char *text)
{
    uint8_t *buf;
    uint32_t len = Str_Length(text);
    int i;

    if (len >= 0x50)
        return 0;
    len += 3;
    buf = g_netMsgCH;
    Mem_Move(buf, (const uint8_t *)g_netTxCH, 2);
    Str_Copy((char *)buf + 2, text);
    switch ((uint32_t)target + 4u) {
    case 0:
        break;
    case 1:
        for (i = 0; i < g_netGame->playerCount; i++) {
            uint32_t id = g_netGame->players[(uint32_t)i].object;

            if (PTRTAB(id) != 0 && UNIT(id)->driver.u32 == 1 && Unit_SideOf((int)id) == 1)
                Net_DpSend_1007e950(g_netGame->keys[(uint32_t)i], buf, (int)len, 1);
        }
        break;
    case 2:
        for (i = 0; i < g_netGame->playerCount; i++) {
            uint32_t id = g_netGame->players[(uint32_t)i].object;

            if (PTRTAB(id) != 0 && UNIT(id)->driver.u32 == 1 && Unit_SideOf((int)id) == 0 && id != SELF)
                Net_DpSend_1007e950(g_netGame->keys[(uint32_t)i], buf, (int)len, 1);
        }
        break;
    case 3:
        Net_DpSend_1007e920(buf, (int)len, 1);
        break;
    default:
        if (UNIT(target)->driver.u32 == 1)
            Net_DpSend_1007e950(g_netGame->keys[(uint32_t)Net_PlayerOfObject((uint32_t)target)], buf, (int)len, 1);
        break;
    }
    return 1;
}

// FUNCTION: HGSIM 0x1003ffe9
void __cdecl Net_SendDamageLevels(int index)
{
    uint8_t *msg = g_netMsgDM;
    UnitPtr entry;
    GearPtr block;
    int changed = 0;
    int i;

    Mem_Move(msg, (const uint8_t *)g_netTxDM, 2);
    entry = PTRTAB(index);
    if (entry == 0)
        return;
    block = entry->gearRec;
    msg[2] = (uint8_t)index;
    U16(msg, 3) = (uint16_t)entry->effectNumber.u32;
    for (i = 0; i < 0x11; i++) {
        PartPtr e = PART_AT(block->parts, (uint32_t)i);
        int32_t divisor = e->at038.s32;
        int32_t level;

        if (divisor != 0) {
            double sum = (double)e->at008.f32 * (double)g_netHalf + (double)e->at000.f32 * (double)g_netHalf;

            level = (int32_t)(0xfu - (uint32_t)Render_Ftol(sum * (double)g_netThree / (double)divisor));
        } else {
            level = 0;
        }
        if (level < 0)
            level = 0;
        if (level > 0xf)
            level = 0xf;
        if (X87_LessOrUnordered((double)e->at008.f32, (double)g_netTiny))
            msg[5 + i] = (uint8_t)(level | 0x10);
        else
            msg[5 + i] = (uint8_t)level;
        if (msg[5 + i] != g_net10Row[entry->number.u32][5 + i]) {
            changed = 1;
            g_net10Row[entry->number.u32][5 + i] = msg[5 + i];
        }
    }
    if (changed != 0)
        Net_DpSend_1007e920(msg, 0x16, 1);
}
