#include "nav_remove.h"
#include "../data/units.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/readout.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"

#define TABLE_COUNT ((int32_t)g_nav.count)
#define TABLE_ENTRY(i) ((uint8_t *)&g_nav.points[(uint32_t)(i)])

// FUNCTION: HGSIM 0x100ca417
int __cdecl Nav_Remove(uint32_t a, uint32_t b)
{
    int index;
    int i;

    if ((b & 0x100) == 0)
        return -1;
    index = (int)(b & 0xff);
    if (index >= TABLE_COUNT)
        return -1;
    if (((int16_t)g_nav.points[(uint32_t)index].flags & 1) == 0 || (a | 0x200) != g_nav.points[(uint32_t)index].owner)
        return -1;

    for (i = index; i < TABLE_COUNT - 1; i++)
        Mem_Move(TABLE_ENTRY(i), TABLE_ENTRY(i + 1), sizeof(NavPoint));

    for (i = 0; i < g_unitCount; i++) {
        UnitPtr rec = PTRTAB(i);

        if (rec == 0)
            continue;
        if ((rec->orderKey.u16 & 0x100) != 0 && (int)(rec->orderKey.u16 & 0xff) > index)
            rec->orderKey.u16 = (uint16_t)(rec->orderKey.u16 - 1);
        if ((rec->partnerKey.u16 & 0x100) != 0 && (int)(rec->partnerKey.u16 & 0xff) > index)
            rec->partnerKey.u16 = (uint16_t)(rec->partnerKey.u16 - 1);
        if ((rec->selection.u32 & 0x100) != 0 && (int)(rec->selection.u32 & 0xff) > index && rec->number.u32 != g_playerSelf)
            rec->selection.u32 = rec->selection.u32 - 1;
        if ((rec->navSelection.u32 & 0x100) != 0 && (int)(rec->navSelection.u32 & 0xff) > index && rec->number.u32 != g_playerSelf)
            rec->navSelection.u32 = rec->navSelection.u32 - 1;
        if ((rec->navMark.u32 & 0x100) != 0 && (int)(rec->navMark.u32 & 0xff) > index)
            rec->navMark.u32 = rec->navMark.u32 - 1;
    }
    g_nav.count = (uint32_t)(int32_t)(TABLE_COUNT - 1);
    return TABLE_COUNT;
}
