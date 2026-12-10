#include "../ai/fns_1001.h"
#include "../data/menus.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../util/util.h"
#include "../util/access.h"
#include "../misc/fns_1004.h"
#include "../data/readout.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../ai/unit_find.h"
#include "menu_unit.h"

// FUNCTION: HGSIM 0x10010870
void *__cdecl Menu_UnitStateText(const void *unused1, const void *arg, uint32_t unused3, uint32_t unused4, uint32_t unused5)
{
    uint32_t index = (uint32_t)Unit_FindBySlot((int32_t)((const MenuOption *)arg)->arg);   /* the menu option's +0xc */
    UnitPtr record;
    int16_t word;
    int16_t low;

    if (index >= ((u32a)g_unitCount))
        return 0;
    record = PTRTAB(index);
    if (record->orderState.s16 == 5)
        return 0;
    word = record->partnerKey.s16;
    low = (int16_t)(word & 0xff);
    switch (word & 0xf00) {
    case 0x100:
        return (uint8_t *)g_nav.points[(int32_t)low].name;
    case 0x400:
        return TGT_AT((int32_t)low)->name;
    case 0x200:
        return (PTRTAB((int32_t)low))->name;
    default:
        return 0;
    }
}
