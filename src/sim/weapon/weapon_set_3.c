#include "../misc/fns_100d.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../data/views.h"
#include "../data/world.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/menus10.h"
#include "../data/records10.h"
#include "weapon_set_3.h"


// FUNCTION: HGSIM 0x100d6392
void __cdecl Weapon_SetGroupOfSelected(uint32_t value)
{
    UnitPtr a = PTRTAB(g_playerSelf);
    GearPtr b = a->gearRec;
    WSlotPtr row = WSLOT_AT(b->slots, b->selectedSlot.u32);

    row->group.u32 = value;
}
