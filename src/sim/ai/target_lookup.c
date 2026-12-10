#include "../menu/screen_find.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "target_lookup.h"

// FUNCTION: HGSIM 0x10079ecd
int __cdecl Target_Lookup(const uint8_t *id, int n)
{
    uint32_t index = id[0];
    uint32_t table = (uint32_t)id[1] << 8;
    TargetRecord *record;
    int result = 0;

    switch (table) {
    case 0x100:
        if ((g_nav.points[index].flags & 0x20) != 0 && ((1u << (n & 31)) & (uint32_t)(int32_t)(int16_t)g_nav.points[index].sides) != 0)
            result = 1;
        break;
    case 0x200:
        if (((PTRTAB(index))->flags.s16 & 0x20) != 0 &&
            ((1u << (n & 31)) & (uint32_t)(int32_t)(int16_t)((PTRTAB(index))->flags.u32 >> 16)) != 0)
            result = 1;
        break;
    case 0x400:
        record = TGT_AT(index);
        if ((record->flags.s16 & 0x20) != 0 && ((1u << (n & 31)) & (uint32_t)(int32_t)(int16_t)record->groupBits) != 0)
            result = 1;
        break;
    }
    return result;
}
