#include "../gear/input_release.h"
#include "../data/gearblock.h"
#include "../data/unitparts.h"
#include "../util/access.h"
#include "../menu/fns.h"
#include "../data/renderstate.h"
#include "weapon_clear.h"

// FUNCTION: HGSIM 0x10038a9c
void __cdecl Weapon_ClearSlot(GearPtr obj)
{
    WSlotPtr rec = WSLOT_AT(obj->slots, obj->at5fb.u32);

    rec->state.u32 = 0xffffffffu;
    rec->weaponKind.u32 = 0xffffffffu;
}
