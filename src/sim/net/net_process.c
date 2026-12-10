#include "net_process.h"
#include "../data/targetrecord.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "net_on_2.h"
#include "net_on.h"
#include "../misc/fns.h"
#include <stdint.h>
#include "../world/grid_free_2.h"
#include "../ai/game_shutdown.h"
#include "../ai/clock_aux.h"
#include "../core/clock_reset.h"
#include "../gear/gearstat_sum3.h"
#include "../gear/net_on.h"
#include "gearword_pack.h"
#include "../gfx/lzw_add.h"
#include "net_send.h"
#include "../view/camera_reset.h"
#include "../view/camera_path_2.h"
#include "../view/camera_mode.h"
#include "../gfx/resource_load.h"
#include "../files/camera_mode.h"
#include "net_update.h"
#include "../hud/hud_draw_9.h"
#include "../gear/flashtext_start.h"
#include "hud_save.h"
#include "net_dp.h"
#include "../hud/hud_reset.h"
#include "../fx/node_set.h"
#include "../world/node_world.h"
#include "../world/node_set.h"
#include "../world/node_set_2.h"
#include "../world/str_compare.h"
#include "../crt/crt_c.h"
#include "../files/crt_f.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../core/clock_aux.h"
#include "../crt/crt_f_4.h"
#include "../crt/str_compare.h"
#include "../gear/gear_on.h"
#include "../hud/hud_save.h"
#include "../misc/flashtext_start.h"
#include "net_end.h"
#include "net_object.h"
#include "net_on_10.h"
#include "net_on_11.h"
#include "net_on_5.h"
#include "net_on_6.h"
#include "net_on_7.h"
#include "net_on_8.h"
#include "net_on_9.h"
#include "net_receive.h"
#include "net_unit.h"
#include "../world/node_set_3.h"
static const char g_netTxDA[4] = "DA";  /* "DA" (was 0x1013ad20) */
static const char g_netRxKA[4] = "KA";  /* "KA" (was 0x1013ad1c) */
static const char g_netRxDR[4] = "DR";  /* "DR" (was 0x1013ad18) */
static const char g_netRxPU[4] = "PU";  /* "PU" (was 0x1013ad14) */
static const char g_netRxOR[4] = "OR";  /* "OR" (was 0x1013ad10) */
static const char g_netRxNR[4] = "NR";  /* "NR" (was 0x1013ad0c) */
static const char g_netRxRG[4] = "RG";  /* "RG" (was 0x1013ad08) */
static const char g_netRxDS[4] = "DS";  /* "DS" (was 0x1013ad04) */
static const char g_netRxAI[4] = "AI";  /* "AI" (was 0x1013ad00) */
static const char g_netRxTC[4] = "TC";  /* "TC" (was 0x1013acfc) */
static const char g_netRxCA[4] = "CA";  /* "CA" (was 0x1013acf8) */
static const char g_netRxLA[4] = "LA";  /* "LA" (was 0x1013acf4) */
static const char g_netRxCH[4] = "CH";  /* "CH" (was 0x1013acf0) */
static const char g_netFmtNameText2[8] = "'%s' %s";  /* "'%s' %s" (was 0x1013ace8) */
static const char g_netRxSS[4] = "SS";  /* "SS" (was 0x1013ace4) */
static const char g_netRxEG[4] = "EG";  /* "EG" (was 0x1013ace0) */
static const char g_netRxSU[4] = "SU";  /* "SU" (was 0x1013acdc) */
static const char g_netRxSN[4] = "SN";  /* "SN" (was 0x1013acd8) */
static const char g_netRxGO[4] = "GO";  /* "GO" (was 0x1013acd4) */
static const char g_netRxCO[4] = "CO";  /* "CO" (was 0x1013acd0) */
static const char g_netRxAK[4] = "AK";  /* "AK" (1.2's new message) */
static const char g_netRxKI[4] = "KI";  /* "KI" (was 0x1013accc) */
static const char g_netRxDI[4] = "DI";  /* "DI" (1.2's new message) */
static const char g_netRxDM[4] = "DM";  /* "DM" (was 0x1013acc8) */
static const char g_netRxWE[4] = "WE";  /* "WE" (was 0x1013acc4) */
static const char g_netRxDA[4] = "DA";  /* "DA" (was 0x1013acc0) */
static const char g_netFmtNameText1[8] = "'%s' %s";  /* "'%s' %s" (was 0x1013acb8) */

#define SELF g_playerSelf
#define RECV g_netRecv
#ifndef NETLEFT_FIX
#define NETLEFT_FIX 1
#endif
#define LAST_SEEN(i) (g_net10Heard[(i)])     /* 1.2: 10 players (1.0 0x1015db00) */

static int W9b_Tag(const char *tag, const char *want)
{
    return Str_CompareNoCase(tag, want) == 0;
}

// FUNCTION: HGSIM 0x1003e291
int __cdecl Net_ProcessMessages(void)
{
    int all_ready = 1;
    uint32_t extra;
    char tag[3];
    int who;
    uint16_t type;
    UnitPtr entry;
    char text[0x50];
    int i;

    if (g_quitRequested != 0 && g_netTallied == 0 && Net_SendStart() != 0) {
        g_netTallied = 1;
        g_quitCount += 1;
    }
    if (g_netState != 1)
        return 1;
    if (((int32_t)g_netActive) <= 1)
        return 1;
    g_netHostHeard = 0;
    g_realTime = (uint32_t)Clock_MainElapsed();     /* once; the loop below starts at the receive */
    for (;;) {
        type = (uint16_t)Net_Receive(&extra);
        if (type == 0xfa01)
            break;
        g_w34NetOver = g_gameOver != 0;        /* 1.2: the receive guard, from the game-over flag */
        g_netRxCount += 1;
        tag[0] = (char)RECV[0];
        tag[1] = (char)RECV[1];
        tag[2] = 0;
        /* 1.2 (0x10031a86): the library's "player left" notice is "d2" or "d6" (1.0: "eD"); 1.2 then reads the
           player's key from the notice's first word, the tag itself, so it never finds the player: NETLEFT_FIX 0
           (1.2 exactly). NETLEFT_FIX 1 (default) reads it after the tag, as 1.0 did.
           The notices now come from the network helpers (src/net/hgnet.h H10, Net_Receive): "d6" (group +2, below
           40, never a player key) per group of the leaving player, then "d2" (player +2), from 0, as ANET sent them. */
        if (type == 0 && (U16(RECV, 0) == 0x3264 || U16(RECV, 0) == 0x3664)) {
            type = *(u16a *)(RECV + (NETLEFT_FIX ? 2 : 0));
            who = (int)Net_ObjectOfKey((int16_t)type);
            if (who < 0)
                continue;
            g_netGame->keys[(uint32_t)Net_PlayerOfObject((uint32_t)who)] = 0xfa01;
            entry = PTRTAB(who);
            if (entry == 0)
                continue;
            if (entry->at160 != 0)         /* 1.2: already gone */
                continue;
            if (g_gameOver == 0) {
                /* (the original tests ([0x1017b94c] | 0x80000000) != 0 here, which always holds) */
                Gear_OnPartEvent(0xffffffffu, entry->gearRec, 2);
                Score_RecordKill(-2, entry->gearRec);
                entry->at160 = 1;
            }
            Net_EnumPlayers(type);
            Crt_SPrintf(text, g_netFmtNameText1, (const char *)UADDR(entry, name), g_text.exitedTheGame);
            Hud_ShowMessage(text, ((const char *)(uintptr_t)g_statusText), 0x712, 0x50);
            break;
        }
        who = (int)Net_ObjectOfKey((int16_t)type);
        if ((uint32_t)who == SELF || who < 0)
            continue;
        entry = PTRTAB(who);
        if (entry == 0)
            continue;
        LAST_SEEN(who) = g_realTime;
        if (W9b_Tag(tag, g_netRxDA)) {                             /* "DA" */
            Net_OnUnitState(RECV, who, (int)extra);
            if (entry->flags.s16 & 0x4000) {
                Node_RelinkMovedTree(entry->node);
                Node_RelinkCellsTree(entry->node);
                Node_Update(entry->node);
                entry->flags.u16 = (uint16_t)(entry->flags.u16 & 0xb7ff);
                entry->gearRec->mode.u32 = 2;
                if (entry->driver.u32 != 3)
                    entry->driver.u32 = 1;
                Net_EnumPlayers(0xfa01);
            }
        } else if (W9b_Tag(tag, g_netRxWE)) {                      /* "WE" */
            if (extra == 5)
                Net_OnUnitFlags(RECV);
        } else if (W9b_Tag(tag, g_netRxDM)) {                      /* "DM" */
            if (extra == 0x16)
                Net_OnKilled(RECV);
        } else if (W9b_Tag(tag, g_netRxDI)) {                      /* "DI" (1.2's new message) */
            if (extra == 0xd1)
                Net_OnDamage(RECV);
        } else if (W9b_Tag(tag, g_netRxKI)) {                      /* "KI" */
            if (extra == 0xc)                       /* 1.2: 10 players */
                Net_OnKills(RECV, who);
        } else if (W9b_Tag(tag, g_netRxAK)) {                      /* "AK" (1.2's new message) */
            if (extra == 0xe)
                Net_OnKill(RECV);
        } else if (W9b_Tag(tag, g_netRxCO)) {                      /* "CO" */
            if (extra == 0x1a)
                Net_OnPosition(RECV, who);
        } else if (W9b_Tag(tag, g_netRxGO)) {                      /* "GO" */
            if (extra == 2)
                Net_MarkReady(who);
        } else if (W9b_Tag(tag, g_netRxSN)) {                      /* "SN" */
            if (extra == g_netSnSize)
                Net_OnTargets(RECV, who);
        } else if (W9b_Tag(tag, g_netRxSU)) {                      /* "SU" */
            if (extra == 2)
                Net_OnSuccess(who);
        } else if (W9b_Tag(tag, g_netRxEG)) {                      /* "EG" */
            if (extra == 2)
                Net_EndGame();
        } else if (W9b_Tag(tag, g_netRxSS)) {                      /* "SS" */
            if (extra == 2) {
                const u16a *word = (const u16a *)(RECV + 2);

                if (g_gameOver == 0) {
                    /* (the same always-true test of [0x1017b94c] as above) */
                    Gear_OnPartEvent(0xfffffffeu, entry->gearRec, 2);
                    Score_RecordKill(-2, entry->gearRec);
                }
                g_net10Left[who] = 1;
                Net_EnumPlayers(*word);
                Crt_SPrintf(text, g_netFmtNameText2, (const char *)UADDR(entry, name), g_text.exitedTheGame);
                Hud_ShowMessage(text, ((const char *)(uintptr_t)g_statusText), 0x712, 0x50);
                break;
            }
        } else if (W9b_Tag(tag, g_netRxCH)) {                      /* "CH" */
            Net_OnChat(RECV, who);
        } else if (W9b_Tag(tag, g_netRxLA)) {                      /* "LA" */
        } else if (W9b_Tag(tag, g_netRxCA)) {                      /* "CA" */
            Net_OnOwner(RECV);
        } else if (W9b_Tag(tag, g_netRxTC)) {                      /* "TC" */
            Net_OnClaim(RECV);
        } else if (W9b_Tag(tag, g_netRxAI)) {                      /* "AI" */
            Net_OnUnitOrders(RECV, who);
        } else if (W9b_Tag(tag, g_netRxDS)) {                      /* "DS" */
            Net_OnGroupOrder(RECV);
        } else if (W9b_Tag(tag, g_netRxRG)) {                      /* "RG" */
            Net_OnRegenerate(RECV, who);
        } else if (W9b_Tag(tag, g_netRxNR)) {                      /* "NR" */
            Net_OnSideCounts(RECV);
        } else if (W9b_Tag(tag, g_netRxOR)) {                      /* "OR" */
            Net_OnPacket(RECV);
        } else if (W9b_Tag(tag, g_netRxPU)) {                      /* "PU" */
            Net_OnSlotMessage(RECV);
        } else if (W9b_Tag(tag, g_netRxDR)) {                      /* "DR" */
            Net_OnUnitPosition(RECV);
        } else if (W9b_Tag(tag, g_netRxKA)) {                      /* "KA" */
        } else {
            g_netRxUnknown += 1;
        }
    }
    if ((int16_t)g_netGoPending != 0) {
        if ((g_netSetupFlags & 1) == 0) {
            g_netSetupFlags |= 1;
        } else {
            if ((int32_t)(g_realTime - g_netNextResendA) >= 0) {
                for (i = 0; i < NET10_PLAYERS; i++) {   /* 1.2: 10 players */
                    UnitPtr e;

                    if ((uint32_t)i == SELF || PTRTAB(i) == 0)
                        continue;
                    e = PTRTAB(i);
                    if (e->driver.u32 == 3 && e->owner.s32 >= 0)
                        LAST_SEEN(i) = LAST_SEEN(e->owner.s32);
                    if (e->flags.s16 & 0x4000)
                        continue;
                    if (e->driver.u32 != 1) {
                        if (e->driver.u32 != 3 || e->owner.u32 == SELF)
                            continue;
                    }
                    if ((int32_t)(g_realTime - LAST_SEEN(i)) <= 0x38e)
                        continue;
                    if (e->driver.u32 == 3) {
                        /* 1.2: the host hands the silent player's computer gear on (Net_SendClaim; 1.0 cleared its
                           controller); 1.2's debug print "NextExternalCtrl: ..." here is an empty function */
                        if (g_netRole == 1)
                            Net_SendClaim(i);
                        continue;
                    }
                    if (e->node != 0) {
                        Node_UnlinkTree(e->node);
                        Node_UnlinkCellsTree(e->node);
                    }
                    e->flags.u16 = (uint16_t)(e->flags.u16 | 0x4800);
                    e->at160 = 1;
                    Net_EnumPlayers((uint16_t)i);
                }
                g_netNextResendA = g_realTime + g_netResendTicks;
                Net_SendWeapons((int)SELF);
                Net_SendStateMessage((int)SELF, 0);
                g_netSyncCount += 1;
                if (g_netSyncCount & 1)
                    Net_SendTargets();
                Net_UpdatePlayers();
            }
            if (g_netRole == 1) {
                if (g_netNrSentA != g_netGame->sideCount[0] || g_netNrSentB != g_netGame->sideCount[1])
                    Net_SendListBytes();
            }
            for (i = 0; i < g_unitCount; i++) {
                UnitPtr e = PTRTAB(i);
                uint16_t id;

                if (e->driver.u32 != 0 && e->driver.u32 != 1)
                    continue;
                id = (uint16_t)(e->number.u8 | 0x200);
                if (all_ready != 0 && Net_UnitIsLocal((const unsigned char *)&id) != 0)
                    all_ready = 1;
                else
                    all_ready = 0;
            }
            if (all_ready != 0 && g_gameOver == 0) {
                g_gameOver = 1;
                g_endStarted = 0;
                g_endQuitTick = 0;
                if (g_netActive != 0)
                    Net_SendAe10();
            }
        }
    } else {
        if ((int32_t)(g_realTime - g_netNextResendB) >= 0) {
            for (i = 0; i < g_unitCount; i++) {
                UnitPtr e = PTRTAB(i);

                if (e != 0 && e->driver.u32 == 3 && e->owner.u32 == SELF)
                    Net_SendUnitOrders(i);
            }
            g_netNextResendB = g_realTime + g_netResendTicks;
        }
        if (g_netSetupDone != 0) {
            if (g_netRole == 1) {
                g_net10Ready[SELF] = 1;
                Net_SendAe04();
            } else {
                Net_SendReady();
            }
        } else {
            Net_SendAe0c();
        }
    }
    if (g_netHostHeard == 0 && g_timerMode == 2)
        g_simTime += (uint32_t)Clock_AuxElapsed();
    if (g_timerMode == 2)
        Clock_ResetD8();
    return 1;
}

/* trunc(x * 65536 + 0.5) with the floats at 0x10111508 / 0x1011150c, computed in double like the x87 did. */
static int32_t W9b_Fixed(float x)
{
    return Render_Ftol((double)x * (double)g_net65536 + (double)g_netHalf);
}

// FUNCTION: HGSIM 0x1003eebc
void __cdecl Net_SendStateMessage(int index, int guaranteed)
{
    uint8_t *msg = g_netMsgDA;
    UnitPtr entry;
    GearPtr block;
    uint32_t kind = 0;

    Mem_Move(msg, (const uint8_t *)g_netTxDA, 2);
    entry = PTRTAB(index);
    if (entry == 0)
        return;
    if (entry->driver.u32 != 0 && entry->driver.u32 != 3)
        return;
    block = entry->gearRec;
    U16(msg, 7) = 0;
    msg[9] = 0;
    msg[2] = (uint8_t)index;
    U16(msg, 3) = (uint16_t)entry->selection.u32;
    if ((entry->selection.u32 & 0xf00) == 0x400) {
        kind = entry->selection.u32 & 0xff;
        if (TGT_AT(kind)->flags.s16 & 0x20) {
            uint32_t bit = (uint32_t)1 << (entry->group.u32 & 31);

            if (((uint32_t)(int32_t)(int16_t)TGT_AT(kind)->groupBits & bit) != 0)
                U16(msg, 7) = (uint16_t)(U16(msg, 7) | 0x400);
        }
    }
    U16(msg, 5) = (uint16_t)entry->effectNumber.u32;
    U32(msg, 0xe) = (uint32_t)Render_Ftol((double)entry->posX.f32);
    U32(msg, 0x12) = (uint32_t)Render_Ftol((double)entry->posY.f32);
    U32(msg, 0x16) = (uint32_t)Render_Ftol((double)entry->posZ.f32);
    U32(msg, 0x1a) = (uint32_t)W9b_Fixed(entry->at064.f32);
    U32(msg, 0x1e) = (uint32_t)W9b_Fixed(entry->heading.f32);
    U32(msg, 0x22) = (uint32_t)W9b_Fixed(entry->at06c.f32);
    U32(msg, 0x26) = (uint32_t)Render_Ftol((double)block->speedLimit.f32);
    U32(msg, 0x2a) = (uint32_t)Render_Ftol((double)block->savedSpeed.f32);
    U32(msg, 0x2e) = (uint32_t)W9b_Fixed(block->posX.value.f32);
    U32(msg, 0x32) = (uint32_t)W9b_Fixed(block->posY.value.f32);
    U32(msg, 0x36) = (uint32_t)W9b_Fixed(block->posZ.target.f32);
    U32(msg, 0x3a) = (uint32_t)W9b_Fixed(block->ramp04.target.f32);
    U32(msg, 0x3e) = (uint32_t)W9b_Fixed(block->ramp14.target.f32);
    U16(msg, 7) = (uint16_t)(U16(msg, 7) | (block->mode.u32 & 0xf));
    if (block->atc1d != 0) {
        msg[9] |= 4;
        block->atc19.u32 = 0;
    }
    if (block->atc19.u32 != 0) {
        msg[9] |= block->atc19.u8;
        block->atc1d = 0;
    }
    if (block->stateFlags & 0x80)
        U16(msg, 7) = (uint16_t)(U16(msg, 7) | 0x800);
    if ((int8_t)((block->unit)->control)->at059 != 0)
        U16(msg, 7) = (uint16_t)(U16(msg, 7) | 0x10);
    if (block->at510.s32 > 0 && block->mode.u32 == 2 && block->at514.u32 != 0 && block->at518 != 0)
        U16(msg, 7) = (uint16_t)(U16(msg, 7) | 0x100);
    if (entry->at15c != 0)
        msg[9] |= 0x40;
    if (block->atc21 != 0) {
        U16(msg, 7) = (uint16_t)(U16(msg, 7) | 0x20);
        block->atc25 = 0;
    }
    if (block->atc25 != 0) {
        U16(msg, 7) = (uint16_t)(U16(msg, 7) | 0x40);
        block->atc21 = 0;
    }
    if (block->atc29 == 2) {
        msg[9] |= 8;
        block->atc29 = 0;
    } else if (block->atc29 == 1) {
        msg[9] |= 0x10;
        block->atc29 = 0;
    } else if (block->atc2d != 0) {
        msg[9] |= 0x20;
        block->atc2d = 0;
    }
    U16(msg, 7) = (uint16_t)(U16(msg, 7) | (((uint32_t)block->flags << 12) & 0xf000));
    U32(msg, 0xa) = g_simTime;
    Net_DpSend_1007e920(msg, 0x42, guaranteed != 0 ? 1 : 0);
    if (block->mode.u32 != 4 && block->mode.u32 != 5)
        Net_SendDamageLevels(index);
}
