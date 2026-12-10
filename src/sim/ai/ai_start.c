#include "ai_start.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../util/util.h"
#include "radio_expire.h"
#include "../misc/fns.h"
#include "unit_closing.h"
#include "ai_set.h"
#include "../data/states.h"
#include "../data/orders.h"
#include "../data/sim9.h"
#include "entry_claim.h"
#include "unit_set_6.h"
static const float g_state4000 = 4000.0f;  /* (was 0x1012bb14) */

#define W10bNOW g_simTime

// FUNCTION: HGSIM 0x100bf28e
void __cdecl Ai_StartOrder(UnitPtr obj)
{
    uint8_t *path;

    obj->partnerKey.u16 = obj->orderKey.u16;
    obj->orderTimer.u32 = 0;
    obj->at268.u32 = 0;
    obj->orderStep.u32 = 0;
    obj->orderValue.u32 = 0;
    obj->at264 = 0;
    obj->orderTime.u32 = W10bNOW + 0x235a;
    g_aiOrderSteps.byRecord = 0;
    g_aiOrderSteps.byTime = 0;
    g_aiOrderSteps.byManeuver = 0;
    switch ((uint32_t)(int32_t)obj->aiOrder.s16) {
    case 0:
        obj->orderTime.u32 = W10bNOW + (uint32_t)(Rand_Mod(5) + 8) * 0xb5u;
        break;
    case 1:
        obj->orderTime.u32 = W10bNOW + 0xe24;
        obj->orderValue.u32 = 0xffffffffu;
        break;
    case 3:
        obj->orderStep.u32 = Rand_Mod(2) != 0 ? 1u : 0xffffffffu;
        break;
    case 4:
        obj->orderTime.u32 = W10bNOW + 0x1c48;
        obj->orderStep.u32 = 1;
        obj->orderTimer.u32 = 0;
        break;
    case 5:
        Unit_ClosingRate(obj);
        obj->at264 = 1;
        break;
    case 7:
        if (!(obj->targetRange.f32 >= g_state4000))
            Nav_Reach(obj, obj->number.u32 | 0x200u, (int16_t)(Rand_Mod(2) != 0 ? 4 : 12), 0x461c4000u);
        else
            Nav_Reach(obj, obj->number.u32 | 0x200u, (int16_t)(Rand_Mod(2) != 0 ? 3 : 15), 0x461c4000u);
        break;
    case 8:
        obj->orderTime.u32 = W10bNOW + (uint32_t)(Rand_Mod(0xb) + 0xa) * 0xb5u;
        obj->control->at059 = 1;
        break;
    case 9:
        obj->orderStep.u32 = 0;
        obj->control->at00c.u32 = 0;
        obj->at264 = 1;
        break;
    case 10:
        if (obj->gearRec->at4f4 != 0 && obj->at1fa.s16 == 0xa && obj->at084.s32 == -1) {
            obj->orderTime.u32 = W10bNOW + 0x2d4;
        } else {
            if (obj->kind.u32 != 8)
                obj->control->at059 = 1;
            obj->orderTime.u32 = W10bNOW + 0x5a8;
        }
        break;
    case 11:
        obj->control->at00c.u32 = 0;
        obj->at264 = 1;
        if (obj->orderStep.u32 == 0 || obj->orderStep.u32 == 2)
            obj->control->at01f = 1;
        else
            obj->control->jumpjetFireForward = 1;
        Unit_SetJumpjetEnabled(obj, 1);
        obj->orderTime.u32 = W10bNOW + 0x16a;
        break;
    case 12:
        obj->orderTime.u32 = W10bNOW + 0x46b4;
        Nav_AddAround(obj);
        break;
    case 13:
        obj->orderTime.u32 = W10bNOW + 0x46b4;
        obj->orderStep.u32 = (uint32_t)Rand_Mod(0x10);
        break;
    case 14:
        obj->orderTime.u32 = 0;
        obj->orderStep.u32 = 1;
        obj->orderValue.u32 = 0xffffffffu;
        obj->at220 = 0x80000000u;
        obj->at22c.u16 = 0;
        obj->at22e = 0xffffffffu;
        obj->coverEntry.u32 = 0xffffffffu;
        break;
    case 16:
        if (obj->coverEntry.s32 >= 0 && (path = Entry_Get(obj->coverEntry.s32)) != 0)
            Entry_Claim(path, obj);
        obj->orderTime.u32 = W10bNOW + 0x712;
        break;
    case 17:
        obj->orderTime.u32 = W10bNOW + 0x3fa2;
        obj->orderTimer.u32 = W10bNOW + 0x5a8;
        obj->orderStep.u32 = 0;
        obj->orderStep.u32 = 0x11;
        obj->orderValue.u32 = 0;
        obj->at224.u32 = 0;
        obj->at228 = 0x80000000u;
        if (obj->coverEntry.s32 >= 0 && (path = Entry_Get(obj->coverEntry.s32)) != 0)
            Entry_Claim(path, obj);
        break;
    case 19:
        obj->orderTime.u32 = W10bNOW + 0x2a6c;
        obj->orderStep.u32 = 1;
        obj->orderValue.u32 = 0;
        break;
    case 20:
        obj->orderTime.u32 = W10bNOW + 0xe24;
        obj->orderValue.u32 = 0;
        obj->orderStep.u32 = 1;
        obj->orderTimer.u32 = 0;
        break;
    case 21:
        obj->orderTime.u32 = W10bNOW + 0x389;
        obj->orderStep.u32 = 1;
        obj->orderTimer.u32 = 0;
        break;
    case 22:
    case 23:
        obj->orderTime.u32 = 0;
        obj->orderStep.u32 = 1;
        obj->orderValue.u32 = 0x2710;
        obj->at220 = 0xffffffffu;
        obj->at224.u32 = 0x80000000u;
        break;
    case 24:
    case 25:
        obj->orderTime.u32 = W10bNOW + 0x2d4;
        break;
    case 26:
        obj->orderTime.u32 = W10bNOW + 0x43e;
        obj->orderStep.u32 = 0;
        break;
    case 27:
        obj->orderTimer.u32 = W10bNOW + (uint32_t)(Rand_Mod(4) + 1) * 0x5au;
        obj->orderTime.u32 = obj->orderTimer.u32;
        obj->orderStep.u32 = (uint32_t)Rand_Mod(2);
        break;
    default:     /* 2, 6, 15, 18 and anything else */
        break;
    }
}
