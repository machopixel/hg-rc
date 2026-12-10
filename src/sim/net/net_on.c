#include "../gear/net_on.h"
#include "../data/units.h"
#include "../ai/unit_can.h"
#include "../util/access.h"
#include "net_send.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "net_on.h"

// FUNCTION: HGSIM 0x10040721
void __cdecl Net_UnpackUnitOrders(UnitPtr obj, const void *src)
{
    int i;

    obj->at198 = U16(src, 8);
    for (i = 0; i < 2; i++)
        obj->at180[i] = U32(src, (uint32_t)i * 4);
    obj->at1a0.u16 = U8(src, 0xa);
    obj->at1a2 = U16(src, 0xb);
    obj->at1a4 = U16(src, 0xd);
    obj->orderState.s16 = (int8_t)U8(src, 0xf);
    obj->orderKey.u16 = U16(src, 0x10);
    obj->partnerKey.u16 = U16(src, 0x12);
    obj->orderFlags.u32 = U16(src, 0x14);
    obj->aiOrder.u16 = 0xffff;
    obj->at1fa.u16 = 0xffff;
    obj->aiNext.u32 = 0xffffffffu;
    obj->at23e.u32 = U32(src, 0x16);
    obj->at242.u32 = U32(src, 0x1a);
    Unit_RebuildActions(obj);
    obj->selection.u32 = obj->partnerKey.u16;
}

// FUNCTION: HGSIM 0x1004094e
void __cdecl Net_OnUnitOrders(const void *record, int32_t index)
{
    UnitPtr rec;

    if (g_w34NetOver != 0)          /* 1.2 (0x1003458e): ignored once the game is over */
        return;

    if (index < 0 || index >= g_unitCount)
        return;
    rec = PTRTAB(index);
    if (rec == 0 || rec->driver.s32 != 3 || rec->owner.u32 == g_playerSelf)
        return;
    Net_UnpackUnitOrders((void *)(uintptr_t)rec, (const uint8_t *)record + 3);
}
