#include "../debug/debug_slot.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../render/model_get.h"
#include "../debug/mono_clear.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "ai_pick.h"
#include "unit_pick.h"
#include "../debug/unit_handle.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../data/strings10.h"
#include "unit_pop.h"

// FUNCTION: HGSIM 0x10013eba
int __cdecl Unit_PopAction(UnitPtr obj, void *unused)
{
    uint16_t count;
    uint32_t pair;
    (void)unused;
    if (obj->at198 == 0)
        return 1;
    obj->at198 = (uint16_t)(obj->at198 - 1);
    count = obj->at198;
    pair = obj->at180[count];
    /* the original pushes the low word with the top half of the object pointer; the callee reads 16 bits only */
    Unit_StartAction(obj, (int16_t)(pair & 0xffff), (int16_t)(pair >> 16), 0);
    return 0;
}
