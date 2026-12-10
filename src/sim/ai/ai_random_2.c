#include "../debug/fns.h"
#include "../data/sceneobject.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../misc/fns.h"
#include "../view/view.h"
#include "../data/scene.h"
#include "../data/records9.h"
#include "ai_random_2.h"
#include "target_flags.h"

// FUNCTION: HGSIM 0x100beea2
int __cdecl Ai_RandomFlee(GearPtr obj)
{
    int result = 0;

    if (obj->at514.s32 > 0) {
        if (Rand_Mod((int)((0x14u - obj->at514.u32) << 1)) == 0)
            result = 1;
    }
    return result;
}

// FUNCTION: HGSIM 0x100bf026
AiOrderKey __cdecl Ai_PartnerKey(UnitPtr obj)
{
    UnitPtr entry = 0;
    uint16_t result = 0xffff;

    if ((obj->partnerKey.u16 & 0x200) != 0) {
        uint32_t index = obj->partnerKey.u16 & 0xff;

        entry = PTRTAB(index);
    }
    if (obj->kind.u32 != 1) {
        if (entry == 0) {
            result = 0;
        } else {
            if (Unit_IsVehicleKind((int32_t)entry->kind.u32) != 0) {
                if (Unit_IsVehicleKind((int32_t)obj->kind.u32) == 0)
                    result = 2;
            }
        }
    }
    return (AiOrderKey)result;
}
