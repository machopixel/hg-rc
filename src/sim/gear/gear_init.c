#include "gear_init.h"
#include "../data/units.h"
#include "../gfx/resource_load.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../util/access.h"
#include "../data/records9.h"
#include "../data/strings10.h"
#include "../crt/crt_str_2.h"
#include "../crt/str_compare.h"
#include "anim_set.h"

// FUNCTION: HGSIM 0x100500ab
UnitPtr __cdecl Gear_InitEntry(UnitPtr entry)
{
    uint32_t index = entry->number.u32;
    uint32_t kind;

    entry->at094.u32 = 0;
    entry->animFlags.u32 = 0;
    entry->at08c = 0;
    entry->at088 |= 0x10;
    ((u32a *)g_slotsLast)[index] = 0xffffffffu;
    kind = Anim_SetKindFlags(entry);
    entry->at08c |= kind;
    return entry;
}

