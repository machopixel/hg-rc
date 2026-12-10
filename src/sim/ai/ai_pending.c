#include "ai_pending.h"
#include "../data/units.h"
#include "../files/cache_compare.h"
#include "../gear/heap_alloc.h"
#include "../util/access.h"
#include "../mem/mem.h"
#include "unit_pick.h"
#include "../hud/cache_load.h"
#include "../files/ptrarray_create.h"
#include "../hud/ai_choose.h"
#include "../files/crt_str.h"
#include "../data/pack.h"
#include "../data/texts.h"
#include "../data/strings10.h"

// FUNCTION: HGSIM 0x100bee33
AiOrderKey __cdecl Ai_PendingOrder(UnitPtr obj)
{
    uint16_t word = 0xffff;

    if (obj->aiNext.s32 != -1) {
        if (obj->aiNext.s32 == -2) {
            Unit_StartAction(obj, 4, (int16_t)obj->partnerKey.u16, 0);
            obj->orderFlags.u32 = 1;
        } else {
            word = obj->aiNext.u16;
        }
        obj->aiNext.s32 = -1;
    }
    return (AiOrderKey)word;
}
