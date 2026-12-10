#include "../files/ai_partner.h"
#include "../data/ptrarray.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../debug/fns.h"
#include "ai_fp.h"
#include "unit_can_2.h"
#include "../util/util.h"
#include "../view/view.h"
#include "../data/states.h"
#include "ai_partner.h"
#include "ai_random_2.h"
#include "target_flags.h"

// FUNCTION: HGSIM 0x100bd76b
int __cdecl PtrArray_Insert(PtrArray *arr, void *item, int(__cdecl *compare)(const void *, const void *))
{
    int i;
    int j;

    if (item == 0)
        return 0;
    if (arr->count >= arr->capacity)
        return 0;
    if (compare != 0) {
        for (i = 0; i < arr->count; i++) {
            if (compare(PARR_ITEM(arr, i), item) > 0)
                break;
        }
        for (j = arr->count; j > i; j--)
            PARR_ITEM(arr, j) = PARR_ITEM(arr, j - 1);
        PARR_ITEM(arr, i) = item;
        arr->count = arr->count + 1;
    } else {
        PARR_ITEM(arr, arr->count) = item;
        arr->count = arr->count + 1;
    }
    return 1;
}

// FUNCTION: HGSIM 0x100beee4
int16_t __cdecl Ai_PartnerOrder(UnitPtr obj)
{
    int16_t result = -1;
    UnitPtr partner = 0;
    GearPtr partnerObj = 0;
    GearPtr own = obj->gearRec;

    if ((obj->partnerKey.u16 & 0x200) != 0) {
        partner = PTRTAB(obj->partnerKey.u16 & 0xff);
        partnerObj = partner->gearRec;
    }
    if (obj->kind.s32 == 1) {
        if (Unit_CanAct(own) != 0) {
            result = 10;
        } else if (partner == 0) {
            result = 0;
        } else if (Unit_IsVehicleKind(partner->kind.s32) != 0) {
            result = 0;
        } else if (partner->kind.s32 == 1 && (partnerObj->stateFlags & 0x20) != 0) {
            result = 0;
        } else {
            if (!(obj->targetRange.f32 > g_stateThousand) && Rand_Mod(0x13) == 3)
                return 0x15;
            if (!(obj->targetRange.f32 > g_stateThousand) && Ai_RandomFlee(own) != 0)
                result = 0x14;
        }
    }
    return result;
}
