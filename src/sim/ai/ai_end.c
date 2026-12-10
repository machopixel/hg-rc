#include "ai_end.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "hudobj_fill.h"
#include "../misc/fns.h"
#include "fns_100c.h"
#include "nav_remove.h"
#include "ai_check.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../data/orders.h"
#include "entry_claim.h"
#include "unit_set_6.h"

/* Hands the selected weapon back when bit 0x100 of the word +0x1a8 is set. */
static void W9d_ReleaseWeapon(UnitPtr obj)
{
    if ((obj->orderKey.u16 & 0x100) != 0) {
        Nav_Remove(obj->number.u32, obj->orderKey.u16);
        obj->orderKey.u16 = obj->partnerKey.u16;
    }
}

static void W9d_ClearTarget(UnitPtr obj)
{
    if (obj->at22c.s16 == -1 || g_aiOrderSteps.byRecord == 1 || g_aiOrderSteps.byTime == 1 || g_aiOrderSteps.byManeuver == 1) {
        obj->aiOrder.u16 = 0xffff;
        obj->at1fa.u16 = 0xffff;
        obj->at22e = 0xffffffffu;
        obj->coverEntry.u32 = 0xffffffffu;
    }
}

static void W9d_LeaveEntry(UnitPtr obj)
{
    if (obj->coverEntry.s32 >= 0) {
        unsigned char *entry = Entry_Get((int)obj->coverEntry.u32);

        if (entry != 0)
            Entry_Release(entry, (const unsigned char *)obj);
    }
    Unit_StopAndStand(obj);
}

// FUNCTION: HGSIM 0x100bfa33
void __cdecl Ai_EndOrder(UnitPtr obj)
{
    uint32_t state = (uint32_t)(int32_t)obj->aiOrder.s16;
    CtrlPtr rec = obj->control;

    switch (state) {
    case 1:
        Nav_ClearOwn(obj);
        if ((obj->partnerKey.u16 & 0x200) != 0) {
            int32_t half = obj->orderStep.s32 / 2;
            UnitPtr unit = PTRTAB(obj->partnerKey.u16 & 0xff);

            unit->at270[half] = (uint8_t)(unit->at270[half] - 1);
        }
        break;
    case 4:
        obj->orderTimer.u32 = 0;
        obj->orderStep.u32 = 0;
        break;
    case 5:
        Unit_SetJumpjetEnabled(obj, 0);
        rec->jumpjetFireForward = 0;
        rec->jumpjetFireBackward = 0;
        break;
    case 7:
    case 0xc:
    case 0xd:
        Nav_ClearOwn(obj);
        break;
    case 8:
    case 0xa:
        rec->at059 = 0;
        break;
    case 9:
        Unit_SetJumpjetEnabled(obj, 0);
        break;
    case 0xb:
        rec->jumpjetFireForward = 0;
        rec->jumpjetFireBackward = 0;
        rec->at01f = 0;
        rec->at020 = 0;
        Unit_SetJumpjetEnabled(obj, 0);
        break;
    case 0xe:
        W9d_ReleaseWeapon(obj);
        obj->orderStep.u32 = 0;
        obj->orderValue.u32 = 0;
        obj->at220 = 0;
        W9d_ClearTarget(obj);
        break;
    case 0x10:
        W9d_LeaveEntry(obj);
        break;
    case 0x11:
        if (obj->at22c.s16 == -1) {
            obj->at1fa.u16 = 0xffff;
            obj->aiOrder.u16 = 0xffff;
        }
        W9d_LeaveEntry(obj);
        obj->orderStep.u32 = 0;
        obj->orderValue.u32 = 0;
        obj->at220 = 0;
        obj->at224.u32 = 0;
        obj->at228 = 0;
        obj->orderTimer.u32 = 0;
        Unit_SetStraffe(obj, 2);
        break;
    case 0x13:
        W9d_ReleaseWeapon(obj);
        obj->orderStep.u32 = 0;
        break;
    case 0x14:
        obj->orderTimer.u32 = 0;
        obj->orderStep.u32 = 0;
        obj->orderValue.u32 = 0;
        break;
    case 0x15:
        obj->orderStep.u32 = 0;
        obj->orderTimer.u32 = 0;
        rec->at008.u32 = 0;
        rec->at059 = 0;
        rec->at056 = 0;
        break;
    case 0x16:
    case 0x17:
        W9d_ReleaseWeapon(obj);
        obj->orderStep.u32 = 0;
        obj->orderValue.u32 = 0;
        obj->at220 = 0;
        obj->at224.u32 = 0;
        W9d_ClearTarget(obj);
        break;
    case 0x1a:
        obj->orderStep.u32 = 0;
        Unit_StopAndStand(obj);
        break;
    case 0x1b:
        obj->orderStep.u32 = 0;
        Unit_SetStraffe(obj, 2);
        break;
    default:
        break;
    }
    Ai_ClearOrder(obj);
}
