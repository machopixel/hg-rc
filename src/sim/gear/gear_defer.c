#include "gear_defer.h"
#include "../misc/fns.h"
#include "../debug/mono_clear.h"
#include "../misc/fns_100d.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../data/world.h"
#include "../data/scene.h"
#include "../data/records10.h"
#include "model_pair.h"
#include "../world/slot_add.h"
#include "../world/slot_claim.h"
#include "../world/world_add.h"

// FUNCTION: HGSIM 0x1005aa45
void __cdecl Gear_DeferPart(const char *a0, int a1, int a2, int a3, uint32_t a4, uint32_t a5,
                          const void *a6, uint32_t a7)
{
    int first, second, result;

    if (a3 < 0 || a3 >= 9)
        a3 = 4;
    ((u32a *)g_deferredIds)[((int32_t)g_deferredCount)] = (uint32_t)World_AddOffset(a1);
    first = World_AddOffset(a1);
    first = Gear_DeferredKey((uint32_t)first);
    a2 = World_AddOffset(a2);
    second = Gear_DeferredKey((uint32_t)a2);
    result = Slot_AddRecord(a0, U32(a6, 0x18), U32(a6, 0x1c), U32(a6, 0x20), (uint32_t)second,
                          (int)a7, first, (unsigned short)a5, 0);
    ((u32a *)g_deferredKeys)[((int32_t)g_deferredCount)] = (uint32_t)result;
    Slot_SetWord(((int32_t)g_deferredCount), (uint16_t)a4);
    g_deferredCount = g_deferredCount + 1;
}
