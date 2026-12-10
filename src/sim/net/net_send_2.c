#include "net_send.h"
#include "../data/matchstats.h"
#include "../data/targetrecord.h"
#include "../data/gearparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include <string.h>
#include "../misc/fns_1004.h"
#include "../gear/net_on.h"
#include "gearword_pack.h"
#include "../hud/render_submit.h"
#include "../misc/fns.h"
#include "net_process.h"
#include "../misc/misc_defs_3.h"
#include "net_dp.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../util/x87_less.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/state9.h"
#include "../ai/group_leader_3.h"
#include "../crt/str_compare.h"
#include "net_object.h"
#include "net_on.h"
#include "../../net/hgnet.h"
static const char g_netTxSS[4] = "SS";  /* "SS" (was 0x1013ae24) */
static const char g_netTxSU[4] = "SU";  /* "SU" (was 0x1013ae18) */
static const char g_netTxSN[4] = "SN";  /* "SN" (was 0x1013ae14) */
static const char g_netTxEG[4] = "EG";  /* "EG" (was 0x1013ae10) */
static const char g_netTxKA[4] = "KA";  /* "KA" (was 0x1013ae0c) */
static const char g_netTxGO[4] = "GO";  /* "GO" (was 0x1013ae08) */
static const char g_netTxLA[4] = "LA";  /* "LA" (was 0x1013ae04) */
static const char g_netTxCO[4] = "CO";  /* "CO" (was 0x1013adf4) */
static const char g_netTxKI[4] = "KI";  /* "KI" (was 0x1013adf0) */
static const char g_netTxDR[4] = "DR";  /* "DR" (was 0x1013adec) */
static const char g_netTxPU[4] = "PU";  /* "PU" (was 0x1013ade8) */
static const char g_netTxOR[4] = "OR";  /* "OR" (was 0x1013ade4) */
static const char g_netTxNR[4] = "NR";  /* "NR" (was 0x1013ade0) */
static const char g_netTxRG[4] = "RG";  /* "RG" (was 0x1013ad78) */
static const char g_netTxDS[4] = "DS";  /* "DS" (was 0x1013ad74) */
static const char g_netTxAI[4] = "AI";  /* "AI" (was 0x1013ad70) */
static const char g_netTxCA[4] = "CA";  /* "CA" (was 0x1013ad6c) */
static const char g_netTxWE[4] = "WE";  /* "WE" (was 0x1013ad68) */

#define SELF g_playerSelf
#define LIST_COUNT g_netGame->playerCount
#define LIST_ID(i) g_netGame->players[(uint32_t)(i)].object
#define LIST_KEY(i) g_netGame->keys[(uint32_t)(i)]
/* 1.2's kill table (0x1028cc2c): 10 x 10 words, a row of 0x14 per killer, a column per victim */
#define KILLS(row, col) (*(u16a *)(g_w34Kills + (uint32_t)(row) * 0x14u + (uint32_t)(col) * 2u))

/* 1.2's 10-player rating: the kill table (1.2 0x1028cc2c; 1.0's 8 x 8 at 0x1016552c, row 0x10), the ratings (1.2
   0x107caa60; 1.0's 8 at 0x1015d0f0; the receive guard g_w34NetOver is in misc/misc_netover.c) and the buffer of 1.2's
   new message "AK" (1.2's pointer 0x101314e8, one more 0x100 block) */
int16_t g_w34Rating[10];
uint8_t g_w34AkBuf[0x100];
static const char kW34Ak[4] = "AK";


static void Header(uint8_t *buf, const char *tag)
{
    Mem_Move(buf, tag, 2);
}

// FUNCTION: HGSIM 0x10040376
void __cdecl Net_SendWeapons(int index)
{
    uint8_t *buf = g_netMsgWE;
    UnitPtr entry;
    GearPtr block;
    int i;

    Mem_Move(buf, (const uint8_t *)g_netTxWE, 2);
    entry = PTRTAB(index);
    if (entry == 0)
        return;
    block = entry->gearRec;
    buf[2] = (uint8_t)index;
    U16(buf, 3) = 0;
    for (i = 7; i >= 0; i--) {
        if (block->atbf5[i] != 0) {
            U16(buf, 3) = (uint16_t)(U16(buf, 3) | (uint16_t)(1u << i));
            block->atbf5[i] = 0;
        }
    }
    if (U16(buf, 3) != 0)
        Net_DpSend_1007e920(buf, 5, 0);
}

// FUNCTION: HGSIM 0x10040564
void __cdecl Net_SendClaim(int index)
{
    UnitPtr entry = PTRTAB(index);
    uint8_t *buf;

    if (entry == 0 || entry->driver.u32 != 3)
        return;
    buf = g_netMsgCA;
    buf[2] = (uint8_t)index;
    buf[3] = (uint8_t)entry->owner.u32;
    buf[4] = (uint8_t)SELF;
    entry->owner.u32 = SELF;
    Mem_Move(buf, (const uint8_t *)g_netTxCA, 2);
    Net_DpSend_1007e920(buf, 5, 1);
}

/* Network round, the damage of computer gears run from another machine. 1.2's "TC" (the handover, 0xef bytes,
   sent by Net_SendUnitParts) carries the gear's 17 part records at +0x23, which its receive unpacks; 1.2's new "DI"
   (0xd1 bytes) is meant to keep them in step afterwards, sent with each "AI" update. "DI" has two slips, fixed here.
   NETDI_FIX 1 (default): "DI" goes out with its tag and its
   receive applies it to a gear run from another machine (state 3). NETDI_FIX 0 is 1.2 exactly: the tag lands in the
   "DM" message buffer [0x1015ecb0] (1.2 [0x10131500]), so "DI" goes out untagged and is dropped, and the receive
   tests (state == 0) == 3, never true. */
#ifndef NETDI_FIX
#define NETDI_FIX 1
#endif
static const char kNetDi[4] = "DI";

/* the first three dwords of each of the gear's 17 part records, 0xc bytes each, into buf */
// FUNCTION: HGSIM12 0x100342cf
void __cdecl Net_PackDamage(uint8_t *buf, UnitPtr unit)
{
    PartPtr part = unit->gearRec->parts;
    int i;

    for (i = 0; i < 0x11; i++) {
        U32(buf, (uint32_t)i * 0xc) = part->at000.u32;
        U32(buf, (uint32_t)i * 0xc + 4) = part->at004.u32;
        U32(buf, (uint32_t)i * 0xc + 8) = part->at008.u32;
        part = PART_AT(part, 1);
    }
}

/* and back: buf's 17 records of 0xc bytes into the gear's part records */
// FUNCTION: HGSIM12 0x10034342
void __cdecl Net_UnpackDamage(UnitPtr unit, const uint8_t *buf)
{
    PartPtr part = unit->gearRec->parts;
    int i;

    for (i = 0; i < 0x11; i++) {
        part->at000.u32 = U32(buf, (uint32_t)i * 0xc);
        part->at004.u32 = U32(buf, (uint32_t)i * 0xc + 4);
        part->at008.u32 = U32(buf, (uint32_t)i * 0xc + 8);
        part = PART_AT(part, 1);
    }
}

/* "DI" (0xd1 bytes): unit, its +0x150 word and its 17 parts, sent to all when it differs from the last one sent
   for that player */
// FUNCTION: HGSIM12 0x10033c90
void __cdecl Net_SendDamage(int index)
{
    UnitPtr unit;
    uint8_t *buf = g_net10DiBuf;

#if NETDI_FIX
    Mem_Move(buf, kNetDi, 2);
#else
    Mem_Move(g_netMsgDM, kNetDi, 2);
#endif
    unit = PTRTAB(index);
    if (unit == 0)
        return;
    buf[2] = (uint8_t)index;
    U16(buf, 3) = (uint16_t)unit->effectNumber.u32;
    Net_PackDamage(buf + 5, unit);
    if (memcmp(g_net10DiSent[unit->number.u32], buf, 0xd1) != 0) {
        Mem_Move(g_net10DiSent[unit->number.u32], buf, 0xd1);
        Net_DpSend_1007e920(buf, 0xd1, 1);
    }
}

/* its receive */
// FUNCTION: HGSIM12 0x10033d7b
void __cdecl Net_OnDamage(const uint8_t *msg)
{
    UnitPtr unit;

    if (g_w34NetOver != 0)
        return;
    if (PTRTAB(msg[2]) == 0)
        return;
#if NETDI_FIX
    if (UNIT(msg[2])->driver.u32 != 3)
#else
    if ((UNIT(msg[2])->driver.u32 == 0) != 3)
#endif
        return;
    unit = PTRTAB(msg[2]);
    Net_UnpackDamage(unit, msg + 5);
}

// FUNCTION: HGSIM 0x1004084a
// FUNCTION: HGSIM12 0x10034468
void __cdecl Net_OnClaim(const uint8_t *msg)
{
    UnitPtr entry;

    if (g_w34NetOver != 0)          /* 1.2 (0x10034468): ignored once the game is over */
        return;
    if (SELF != msg[4])
        return;
    entry = PTRTAB(msg[2]);
    if (entry == 0 || entry->driver.u32 != 3)
        return;
    Net_UnpackUnitOrders(entry, msg + 5);
    Net_UnpackDamage(entry, msg + 0x23);      /* 1.2: the handed-over gear's parts, +0x23 of the 0xef-byte "TC" */
    Net_SendClaim((int)entry->number.u32);
}

// FUNCTION: HGSIM 0x100408bd
// FUNCTION: HGSIM12 0x100344ef
void __cdecl Net_SendUnitOrders(int index)
{
    UnitPtr entry;
    uint8_t *buf;

    if (index < 0 || index >= g_unitCount)
        return;
    entry = PTRTAB(index);
    if (entry == 0 || entry->driver.u32 != 3 || entry->owner.u32 != SELF)
        return;
    buf = g_netMsgAI;
    Mem_Move(buf, (const uint8_t *)g_netTxAI, 2);
    buf[2] = (uint8_t)index;
    Net_PackUnitOrders(buf + 3, entry);
    Net_SendDamage(index);          /* 1.2 (0x100344ef): the unit's "DI" first */
    Net_DpSend_1007e920(buf, 0x21, 0);
}

// FUNCTION: HGSIM 0x100409be
int __cdecl Net_SendGroupOrder(int kind, const uint16_t *words)
{
    uint8_t *buf = g_netMsgDS;

    Mem_Move(buf, (const uint8_t *)g_netTxDS, 2);
    buf[2] = (uint8_t)kind;
    if (words == 0) {
        U16(buf, 3) = 0;
        U16(buf, 5) = 0;
    } else {
        U16(buf, 3) = words[0];
        U16(buf, 5) = words[1];
    }
    return Net_DpSend_1007e920(buf, 7, 1);
}

// FUNCTION: HGSIM 0x10040ab8
int __cdecl Net_SendToHost(int kind)
{
    Header(g_netMsgRG, g_netTxRG);
    g_netMsgRG[2] = (uint8_t)kind;
    return Net_DpSend_1007e950(g_netHostKey, g_netMsgRG, 3, 1);
}

/* 1.2 (0x10034b31): the own state first (Net_SendStateMessage), and the two values sent are kept where the message
   loop compares them ([0x1013aca0] the +0x137 byte, [0x1013aca4] the +0x138 byte). 1.0 kept them crossed, so with
   the two bytes different the loop sent "NR" again every frame. */
// FUNCTION: HGSIM 0x10040eb3
// FUNCTION: HGSIM12 0x10034b31
int __cdecl Net_SendListBytes(void)
{
    Net_SendStateMessage((int)SELF, 1);
    Header(g_netMsgNR, g_netTxNR);
    U16(g_netMsgNR, 4) = (uint16_t)g_netGame->sideCount[1];
    g_netNrSentB = (uint32_t)(int32_t)(int16_t)U16(g_netMsgNR, 4);
    U16(g_netMsgNR, 2) = (uint16_t)g_netGame->sideCount[0];
    g_netNrSentA = (uint32_t)(int32_t)(int16_t)U16(g_netMsgNR, 2);
    return Net_DpSend_1007e920(g_netMsgNR, 6, 1);
}

// FUNCTION: HGSIM 0x10040f5f
void __cdecl Net_SendOrder(UnitPtr a, int w, int b, int c)
{
    int i;

    Header(g_netMsgOR, g_netTxOR);
    g_netMsgOR[2] = a->number.u8;   /* the low byte of its number (+4) */
    U16(g_netMsgOR, 3) = (uint16_t)w;
    g_netMsgOR[5] = (uint8_t)b;
    U16(g_netMsgOR, 6) = (uint16_t)c;
    if ((int16_t)w != 0x4200) {
        UnitPtr entry = PTRTAB((uint32_t)(int32_t)(int16_t)w & 0xff);

        if (entry->driver.u32 == 3 && entry->owner.s32 >= 0)
            Net_DpSend_1007e950(LIST_KEY(Net_PlayerOfObject(entry->owner.u32)), g_netMsgOR, 8, 1);
        return;
    }
    for (i = 0; i < LIST_COUNT; i++) {
        uint32_t id = LIST_ID(i);

        if (PTRTAB(id) != 0 && UNIT(id)->driver.u32 == 1 && Unit_SideOf((int)id) == 0 && id != SELF)
            Net_DpSend_1007e950(LIST_KEY(i), g_netMsgOR, 8, 1);
    }
}

// FUNCTION: HGSIM 0x10041203
int __cdecl Net_SendByteDword(int kind, uint32_t value)
{
    Header(g_netMsgPU, g_netTxPU);
    g_netMsgPU[2] = (uint8_t)kind;
    U32(g_netMsgPU, 3) = value;
    return Net_DpSend_1007e920(g_netMsgPU, 7, 1);
}

// FUNCTION: HGSIM 0x100412cb
int __cdecl Net_SendTwoBytesDword(int kind, int sub, uint32_t value)
{
    Header(g_netMsgDR, g_netTxDR);
    g_netMsgDR[2] = (uint8_t)kind;
    g_netMsgDR[3] = (uint8_t)sub;
    U32(g_netMsgDR, 4) = value;
    return Net_DpSend_1007e920(g_netMsgDR, 8, 1);
}

// FUNCTION: HGSIM 0x100413c7
// FUNCTION: HGSIM12 0x10035088
void __cdecl Net_SendKills(void)
{
    int i;

    Header(g_netMsgKI, g_netTxKI);
    for (i = 0; i < 10 && PTRTAB(i) != 0; i++)
        g_netMsgKI[2 + i] = (uint8_t)KILLS(i, SELF);
    Net_DpSend_1007e920(g_netMsgKI, 0xc, 1);
    Net_TallyKills();
}

// FUNCTION: HGSIM 0x10041444
// FUNCTION: HGSIM12 0x10035105
void __cdecl Net_TallyKills(void)
{
    int16_t before = g_w34Rating[SELF];
    int i, j;

    for (i = 0; i < 10; i++)
        g_w34Rating[i] = 0;
    for (i = 0; i < 10 && PTRTAB(i) != 0; i++) {
        for (j = 0; j < 10 && PTRTAB(j) != 0; j++) {
            if ((PTRTAB(i))->group.u32 == (PTRTAB(j))->group.u32)
                g_w34Rating[j] = (int16_t)(g_w34Rating[j] - (int16_t)KILLS(j, i));
            else
                g_w34Rating[j] = (int16_t)(g_w34Rating[j] + (int16_t)KILLS(j, i));
        }
    }
    if (before != g_w34Rating[SELF]) {
        int now = g_w34Rating[SELF];

        /* 1.2: dpReportScore(g_netSession, hi(now) | own key, now) (HGSIM12 0x1003523a) queued the rating for
           Activision's game server (ANET dpscore.c:222); the result was ignored. No server yet: nothing is sent. */
#if 0 /* INTERNET (later): the conversion, for a server-based version (src/net/hgnet.cpp HgNet_ReportScore) */
        HgNet_ReportScore(g_netSession, (uint16_t)(((uint32_t)now & 0xffff0000u) | g_netOwnKey), now);
#endif
        (void)now;
    }
}

// FUNCTION: HGSIM 0x1004158c
// FUNCTION: HGSIM12 0x1003524d
void __cdecl Net_OnKills(const uint8_t *msg, int column)
{
    int i;

    if (g_w34NetOver != 0)
        return;
    for (i = 0; i < 10 && PTRTAB(i) != 0; i++)
        KILLS(i, column) = msg[2 + i];
    Net_TallyKills();
    Match_FindLeader();
}

/* 1.2's new message "AK": the kills of the unit `unit` (a kind-3 unit of the local player) by everyone */
// FUNCTION: HGSIM12 0x100352b7
void __cdecl Net_SendKill(uint8_t killer, int unit)
{
    int i;

    Mem_Move(g_w34AkBuf, kW34Ak, 2);
    g_w34AkBuf[2] = killer;
    g_w34AkBuf[3] = (uint8_t)unit;
    for (i = 0; i < 10 && PTRTAB(i) != 0; i++)
        g_w34AkBuf[4 + i] = (uint8_t)KILLS(i, unit);
    Net_DpSend_1007e920(g_w34AkBuf, 0xe, 1);
    Net_TallyKills();
}

/* its receive: the column of the unit named in the message */
// FUNCTION: HGSIM12 0x10035348
void __cdecl Net_OnKill(const uint8_t *msg)
{
    uint8_t unit;
    int i;

    if (g_w34NetOver != 0)
        return;
    unit = msg[3];
    for (i = 0; i < 10 && PTRTAB(i) != 0; i++)
        KILLS(i, unit) = msg[4 + i];
    Net_TallyKills();
    Match_FindLeader();
}

// FUNCTION: HGSIM 0x100415eb
int __cdecl Net_SendPosition(int id, float x, float y, float z)
{
    uint8_t *buf = g_netMsgCO;
    GearPtr block;

    Mem_Move(buf, (const uint8_t *)g_netTxCO, 2);
    U32(g_netMsgCO, 2) = (uint32_t)Render_Ftol((double)-x * (double)g_net65536 + (double)g_netHalf);
    U32(g_netMsgCO, 6) = (uint32_t)Render_Ftol((double)-y * (double)g_net65536 + (double)g_netHalf);
    U32(g_netMsgCO, 0xa) = (uint32_t)Render_Ftol((double)-z * (double)g_net65536 + (double)g_netHalf);
    block = UNIT(SELF)->gearRec;
    U32(g_netMsgCO, 0xe) = (uint32_t)Render_Ftol((double)block->at554[0] * (double)g_net65536 + (double)g_netHalf);
    U32(g_netMsgCO, 0x12) = (uint32_t)Render_Ftol((double)block->at554[1] * (double)g_net65536 + (double)g_netHalf);
    U32(g_netMsgCO, 0x16) = (uint32_t)Render_Ftol((double)block->at554[2] * (double)g_net65536 + (double)g_netHalf);
    return Net_DpSend_1007e950(LIST_KEY(Net_PlayerOfObject((uint32_t)id)), g_netMsgCO, 0x1a, 0);
}

// FUNCTION: HGSIM 0x1004185b
int __cdecl Net_SendAe04(void)
{
    Header(g_netMsgShort, g_netTxLA);
    return Net_DpSend_1007e920(g_netMsgShort, 2, 0);
}

// FUNCTION: HGSIM 0x10041888
int __cdecl Net_SendReady(void)
{
    Header(g_netMsgShort, g_netTxGO);
    if (g_netRole == 1) {
        g_netGoPending = 1;
        return Net_DpSend_1007e920(g_netMsgShort, 2, 0);
    }
    return Net_DpSend_1007e950(g_netHostKey, g_netMsgShort, 2, 0);
}

// FUNCTION: HGSIM 0x100418e3
void __cdecl Net_MarkReady(int who)
{
    if (SELF == (uint32_t)who)
        return;
    if (g_netRole == 1) {
        int n;

        g_net10Ready[who] = 1;
        n = HgNet_NumPlayers(g_netSession) - 1;   /* 1.2: dpNumPlayers (HGSIM12 0x100356f4); the helpers' table */
        while (n >= 0 && (int8_t)g_net10Ready[LIST_ID(n)] == 1)
            n--;
        if (n == -1)
            Net_SendReady();
    } else if ((uint32_t)who == Net_ObjectOfKey((int16_t)g_netHostKey)) {
        g_netSetupFlags |= 1;
        g_netGoPending = 1;
    }
}

// FUNCTION: HGSIM 0x10041997
int __cdecl Net_SendAe0c(void)
{
    Header(g_netMsgShort, g_netTxKA);
    if (g_netRole == 1)
        return Net_DpSend_1007e920(g_netMsgShort, 2, 0);
    return Net_DpSend_1007e950(g_netHostKey, g_netMsgShort, 2, 0);
}

// FUNCTION: HGSIM 0x100419e9
int __cdecl Net_SendAe10(void)
{
    Header(g_netMsgShort, g_netTxEG);
    return Net_DpSend_1007e920(g_netMsgShort, 2, 1);
}

// FUNCTION: HGSIM 0x10041a47
int __cdecl Net_SendTargets(void)
{
    uint8_t acc = 0;
    int bits = 0;
    int i;
    uint8_t *out = g_netMsgSN + 2;

    g_netSnSize = 0x27;
    Mem_Move(g_netMsgSN, (const uint8_t *)g_netTxSN, 2);
    U32(out, 0) = g_netSyncCount;
    out += 4;
    for (i = 0; i < 0xfe; i++) {
        acc = (uint8_t)(acc << 1);
        if (((int)TGT_AT(i)->flags.s16 & 4) != 0)
            acc |= 1;
        if (++bits == 8) {
            bits = 0;
            *out++ = acc;
            acc = 0;
        }
    }
    return Net_DpSend_1007e920(g_netMsgSN, (int)g_netSnSize, 0);
}

// FUNCTION: HGSIM 0x10041c00
void __cdecl Net_SendHostOnce(void)
{
    Header(g_netMsgShort, g_netTxSU);
    if (g_netSuSent == 0) {
        g_matchStats.scorer.u32 = SELF;
        Net_DpSend_1007e920(g_netMsgShort, 2, 1);
        g_netSuSent = 1;
    }
}

// FUNCTION: HGSIM 0x100420a0
int __cdecl Net_SendStart(void)
{
    if (g_netActive != 0 && g_netSession != 0 && g_netSsSent == 0) {
        g_netSsSent = 1;
        Header(g_netMsgShort, g_netTxSS);
        Net_DpSend_1007e920(g_netMsgShort, 2, 1);
    }
    if (g_netState != 1)
        return 1;
    g_netState = 2;
    g_netRole = 0;
    g_timerMode = 0;
    return 1;
}

/* 1.2's host before the last host change (1.2 0x10110144); its player list callback compares the new host with it */
uint32_t g_net10OldHost;

/* The player list callback of the host change (dpEnumPlayers, __stdcall: key, flag, two more): a listed player has
   been heard now; the lowest key that is neither the player leaving ([0x1013acb0]) nor one that left becomes the
   host ([0x1015ecd8]). 1.2 (0x10035f3e): when the host is not the one before the change, a pending request
   ([0x1015f200]) is cancelled. Was original code (0x10042125). */
// FUNCTION: HGSIM 0x10042125
// FUNCTION: HGSIM12 0x10035f3e
void __stdcall Net_EnumPlayerCallback(uint32_t key, uint32_t listed, uint32_t unused3, uint32_t unused4)
{
    int index;

    (void)unused3;
    (void)unused4;
    if (listed == 0)
        return;
    index = (int)Net_ObjectOfKey((int16_t)key);
    if (index < 0)
        return;
    g_net10Heard[index] = g_realTime;
    if ((uint16_t)key < g_netHostKey && (uint16_t)key != g_netLeavingKey && g_net10Left[index] == 0)
        g_netHostKey = (uint16_t)key;
    if ((uint32_t)g_netHostKey != g_net10OldHost)
        g_respawnPending = 0;
}

// FUNCTION: HGSIM 0x100421b0
// FUNCTION: HGSIM12 0x10035fe7
void __cdecl Net_EnumPlayers(int word)
{
    g_netLeavingKey = (uint16_t)word;
    g_net10OldHost = g_netHostKey;                 /* 1.2 */
    g_netHostKey = g_netOwnKey;
    /* 1.2: dpEnumPlayers(g_netSession, NULL, Net_EnumPlayerCallback, 0, 0) (HGSIM12 0x1003601d), synchronous, ending
       with (0xfa01, NULL); now the helpers' player table (src/net/hgnet.h H6), the same calls in the same order. The
       callback keeps 1.2's shape (four dwords, __stdcall). */
    HgNet_EnumPlayers(g_netSession, NULL, (HgNetPlayerCallback)Net_EnumPlayerCallback, NULL, 0);
    if (HgNet_NumPlayers(g_netSession) == 1) {   /* 1.2: dpNumPlayers (HGSIM12 0x1003602f) */
        g_netState = 2;
        g_netRole = 0;
        g_timerMode = 0;
        g_netGoPending = 0;
    } else if ((uint32_t)g_netOwnKey == (uint32_t)g_netHostKey) {
        g_netState = 1;
        g_netRole = 1;
        g_timerMode = 0;
    } else {
        g_netState = 1;
        g_netRole = 2;
        g_timerMode = 2;
    }
}
