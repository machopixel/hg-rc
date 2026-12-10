#include "net_on_2.h"
#include "../data/targetrecord.h"
#include "../data/gearparts.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../misc/fns.h"
#include "../world/collide_nearest.h"
#include "net_send.h"
#include "../hud/hud_draw_9.h"
#include "../gear/flashtext_start.h"
#include "hud_save.h"
#include "gear_respawn.h"
#include "../fx/node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../files/crt_f.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../crt/crt_f_4.h"
#include "../gear/gear_on.h"
#include "../gear/gear_respawn.h"
#include "../hud/hud_save.h"
#include "../misc/flashtext_start.h"
#include "net_object.h"
#include "../world/node_set_3.h"
static const char g_netFmtNameText5[8] = "'%s' %s";  /* "'%s' %s" (was 0x1013ad44) */
static const char g_netFmtNameText4[8] = "'%s' %s";  /* "'%s' %s" (was 0x1013ad3c) */
static const char g_netFmtNameTextName1[16] = "'%s' %s '%s'.";  /* "'%s' %s '%s'." (was 0x1013ad2c) */
static const char g_netFmtNameText3[8] = "'%s' %s";  /* "'%s' %s" (was 0x1013ad24) */
static const float g_net60 = 60.0f;  /* (was 0x1011152c) */

/* Network round: 1.2's network functions that were still original code in 1.0's form. */

#define UNIT_AT(i) PTRTAB(i)
#define SELF g_playerSelf
#define SCALE16 g_netOneOver65536                 /* 1 / 65536 */

// FUNCTION: HGSIM 0x1003f3f8
// FUNCTION: HGSIM12 0x10032cbe
void __cdecl Net_OnUnitState(const uint8_t *msg, int who, int size)
{
    /* the message text: 1.2's 80-byte buffers take "'%s' %s '%s'." with two player names (44-byte fields) and
       a text, which can run past 80 bytes; a larger buffer here (the text shown is the same) */
    char text[0x100];
    uint32_t idx;
    CtrlPtr view; GearPtr gear;
    UnitPtr unit;
    float lag, x, y, z, ground;
    double drop;
    int32_t killer;
    uint16_t keep;

    (void)who;      /* 1.2 takes the unit from the message */
    if (g_w34NetOver != 0)
        return;
    idx = msg[2];
    lag = (float)(int32_t)(g_simTime - U32(msg, 10));
    if ((int32_t)(g_simTime - U32(msg, 10)) < 0)
        lag = 0.0f;
    if (g_netLag == 0.0f)
        g_netLag = lag;
    else
        g_netLag = (float)((double)g_netLag * 0.8 + (double)lag * 0.2);
    if ((double)((int32_t)g_netResendTicks) < (double)g_netLag)
        g_netLag = (float)((int32_t)g_netResendTicks);
    if (size != 0x42 || UNIT_AT(idx) == 0 || SELF == idx || (int32_t)idx >= g_unitCount)
        return;
    /* (1.0 also returned here for a unit of state 3 run by the local player; 1.2 does not) */
    g_net10Heard[idx] = g_realTime;
    if (S32(msg, 10) < (int32_t)g_net10Db20[idx])
        return;
    g_net10Db20[idx] = U32(msg, 10);
    unit = UNIT_AT(idx);
    gear = unit->gearRec;
    /* 1.2: a unit whose second part is gone (its value under 1e-7) is marked */
    if ((PART_AT(gear->parts, 1))->at008.f32 < 1e-07f && g_net10Mark[idx] == 0)     /* 1.2's float at 0x100eb700 */
        g_net10Mark[idx] = 1;
    unit->selection.s32 = S16(msg, 3);
    if ((S16(msg, 3) & 0xf00) == 0x400 && (U16(msg, 7) & 0x400) != 0) {
        uint32_t k = unit->selection.u32 & 0xff;

        TGT_AT(k)->flags.u16 |= 0x20;
        TGT_AT(k)->groupBits |= (uint16_t)(1u << (unit->group.u32 & 0x1f));
    }
    unit->effectNumber.u32 = U16(msg, 5);
    unit->flags.u16 |= 1;
    if (idx == Net_ObjectOfKey((int16_t)g_netHostKey)) {
        g_netHostHeard = 1;
        if (g_netRole == 2)
            g_simTime = U32(msg, 10);
    }
    if ((msg[9] & 0x40) != 0)
        unit->at15c = 1;
    unit->posX.f32 = (float)S32(msg, 0xe);
    unit->posY.f32 = (float)S32(msg, 0x12);
    unit->posZ.f32 = (float)S32(msg, 0x16);
    unit->at064.f32 = (float)((double)S32(msg, 0x1a) * (double)SCALE16);
    unit->heading.f32 = (float)((double)S32(msg, 0x1e) * (double)SCALE16);
    unit->at06c.f32 = (float)((double)S32(msg, 0x22) * (double)SCALE16);
    gear->speedLimit.f32 = (float)S32(msg, 0x26);
    gear->savedSpeed.f32 = (float)S32(msg, 0x2a);
    x = (float)((double)gear->at548.f32 * (double)g_netLag + (double)unit->posX.f32);
    y = (float)((double)gear->at54c.f32 * (double)g_netLag + (double)unit->posY.f32);
    z = (float)((double)gear->at550.f32 * (double)g_netLag + (double)unit->posZ.f32);
    ground = (float)Cell_TestPoint(x, y, z);
    drop = ((double)y - (double)gear->speedLimit.f32) - (double)ground;
    if (drop < (double)g_net60 && unit->at15c == 0) {
        unit->posX.f32 = x;
        unit->posY.f32 = y;
        unit->posZ.f32 = z;
    }
    gear->posX.value.f32 = (float)((double)S32(msg, 0x2e) * (double)SCALE16);
    gear->posX.target.f32 = (float)((double)S32(msg, 0x2e) * (double)SCALE16);
    gear->posY.value.f32 = (float)((double)S32(msg, 0x32) * (double)SCALE16);
    gear->posY.target.f32 = (float)((double)S32(msg, 0x32) * (double)SCALE16);
    gear->posZ.target.f32 = (float)((double)S32(msg, 0x36) * (double)SCALE16);
    gear->ramp04.target.f32 = (float)((double)S32(msg, 0x3a) * (double)SCALE16);
    gear->ramp14.target.f32 = (float)((double)S32(msg, 0x3e) * (double)SCALE16);
    view = (gear->unit)->control;
    view->at000.u32 = gear->ramp14.target.u32;
    gear->mode.u32 = U16(msg, 7) & 0xf;
    if (gear->atc19.u32 == 0 && (msg[9] & 3) != 0) {
        gear->atc15.u32 = msg[9] & 3;
        gear->atc1d = 0;
        gear->atc19.u32 = 1;
    }
    if ((msg[9] & 4) != 0 && gear->atc1d == 0) {
        view->at055 = 1;
        gear->atc1d = 1;
        gear->atc19.u32 = 0;
    }
    if ((U16(msg, 7) & 0x800) == 0)
        gear->stateFlags &= 0xff7f;
    else
        gear->stateFlags |= 0x80;
    keep = gear->flags & 0xfff0;
    gear->flags = (uint16_t)(U16(msg, 7) >> 0xc);
    gear->flags |= keep;
    if ((U16(msg, 7) & 0x100) == 0) {
        gear->atc31 = 0;
        view->jumpjetEnabled = 0;
    } else if (gear->atc31 == 0) {
        view->jumpjetEnabled = 1;
        gear->atc31 = 1;
    } else {
        view->jumpjetEnabled = 0;
    }
    if ((U16(msg, 7) & 0x20) != 0 && gear->atc21 == 0) {
        view->crouch = 1;
        gear->atc21 = 1;
        gear->atc25 = 0;
    }
    if ((U16(msg, 7) & 0x40) != 0 && gear->atc25 == 0) {
        view->crouch = 0;
        gear->atc21 = 0;
        gear->atc25 = 1;
    }
    if ((msg[9] & 8) != 0)
        view->straffeLeft = 1;
    if ((msg[9] & 0x10) != 0)
        view->straffeRight = 1;
    if ((msg[9] & 0x20) != 0) {
        view->straffeRight = 0;
        view->straffeLeft = 0;
    }
    view->at059 = (U16(msg, 7) & 0x10) != 0;
    if (gear->mode.u32 == 4 || gear->mode.u32 == 5) {
        killer = unit->effectNumber.s16;
        if (g_net10Mark[unit->number.u32] != 1) {
            /* (both test (flags | 0x80000000) != 0, always true) */
            Gear_OnPartEvent((uint32_t)killer, gear, 2);
            Score_RecordKill(killer, gear);
            if (killer < 0 || killer > 9 || killer >= g_unitCount)
                Crt_SPrintf(text, g_netFmtNameText4, (const char *)(uintptr_t)(UADDR(unit, name)),
                            g_text.destroyed);
            else if (killer == unit->number.s32)
                Crt_SPrintf(text, g_netFmtNameText3, (const char *)(uintptr_t)(UADDR(unit, name)),
                            g_text.destroyed);
            else
                Crt_SPrintf(text, g_netFmtNameTextName1, (const char *)(uintptr_t)(UADDR(unit, name)),
                            g_text.destroyedBy, (UNIT_AT(killer))->name);
            Hud_ShowMessage(text, g_statusText, 0x712, 0x50);
            g_net10Mark[unit->number.u32] = 1;
        }
    } else if (g_net10Mark[unit->number.u32] == 1) {
        UnitPtr back;

        Gear_Respawn((int32_t)unit->number.u32, 0, 0, 0);
        back = UNIT_AT(unit->number.u32);
        if (back != 0) {
            Node_RelinkMovedTree(back->node);
            Node_RelinkCellsTree(back->node);
            Node_Update(back->node);
            back->flags.u16 &= 0xb7ff;
            Crt_SPrintf(text, g_netFmtNameText5, (const char *)(uintptr_t)(UADDR(unit, name)),
                        g_text.resurrected);
            Hud_ShowMessage(text, g_statusText, 0x712, 0x50);
            g_net10Mark[unit->number.u32] = 0;
        }
    }
}
