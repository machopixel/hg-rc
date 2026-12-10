#include "gearword_pack.h"
#include "../data/netpackets.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "net_send.h"
#include "../data/netgame.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../weapon/weapon_select_2.h"

// FUNCTION: HGSIM 0x1004044c
void __cdecl Net_OnUnitFlags(void *p)
{
    NetUnitSlotsPacket *pk = (NetUnitSlotsPacket *)p;
    GearPtr block;
    int i;

    if (g_w34NetOver != 0)          /* 1.2 (0x10033ec2): ignored once the game is over */
        return;

    if (PTRTAB(pk->unit) == 0)
        return;
    if (g_playerSelf == pk->unit)
        return;
    if (UNIT(pk->unit)->driver.u32 == 3 && UNIT(pk->unit)->owner.u32 == g_playerSelf)
        return;
    if (!((int32_t)pk->unit < g_unitCount))
        return;

    block = UNIT(pk->unit)->gearRec;
    for (i = 0; i < 8; i++) {
        if ((pk->slots & 1) != 0) {
            WSlotPtr rec = WSLOT_AT(block->slots, (uint32_t)i);

            block->selectedSlot.u32 = (uint32_t)i;
            rec->state.u32 = 2;
            g_selectWords[i] = 1;
        }
        pk->slots = (uint16_t)(pk->slots >> 1);
    }
    Weapon_ApplySelection((void *)(uintptr_t)block);
}

// FUNCTION: HGSIM 0x10040645
void __cdecl Net_PackUnitOrders(void *dst, UnitPtr src)
{
    int i;

    NetUnitOrders *o = (NetUnitOrders *)dst;

    o->at198 = src->at198;
    for (i = 0; i < 2; i++)
        o->at180[i] = src->at180[i];
    o->at1a0 = src->at1a0.u8;
    o->at1a2 = src->at1a2;
    o->at1a4 = src->at1a4;
    o->orderState = src->orderState.u8;
    o->orderKey = src->orderKey.u16;
    o->partnerKey = src->partnerKey.u16;
    o->orderFlags = src->orderFlags.u16;
    o->at23e = src->at23e.u32;
    o->at242 = src->at242.u32;
}

// FUNCTION: HGSIM 0x10040f2d
void __cdecl Net_OnSideCounts(void *p)
{
    if (g_w34NetOver != 0)          /* 1.2 (0x10034bbc): ignored once the game is over */
        return;
    g_netGame->sideCount[1] = ((const NetSideCountsPacket *)p)->side1;
    g_netGame->sideCount[0] = ((const NetSideCountsPacket *)p)->side0;
}
