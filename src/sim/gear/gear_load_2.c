#include "../debug/mono_clear.h"
#include "../data/slotimage.h"
#include "../data/hudobject.h"
#include "../data/scenenode.h"
#include "../data/gearparts.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../world/str_compare.h"
#include "../util/hudobj_init.h"
#include "../util/access.h"
#include "../data/weapons.h"
#include "../data/entries.h"
#include "../data/debug.h"
#include "../data/strings9.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../crt/str_compare.h"
#include "gear_load_2.h"
#include "../hud/hudobj_init.h"

// FUNCTION: HGSIM 0x10038ad5
// FUNCTION: HGSIM12 0x1002cdc5
void __cdecl Gear_LoadSlotImage(GearPtr obj, SlotImage *rec)
{
    int n = 0;
    int i;
    int found = 0;
    WSlotPtr slot = 0;

    for (i = 0; i < 8; i++) {
        slot = WSLOT_AT(obj->slots, (uint32_t)i);
        if (slot->weaponKind.s32 == -1) {
            found = 1;
            break;
        }
    }
    if (!found)
        return;

    /* 1.2 (0x1002cdc5): with no selected slot yet (+0x5fb -1, set by the gear set-up) the first one mounted becomes it */
    if (obj->at5fb.s32 == -1) {
        rec->slot.at11c = (uint32_t)i;
        obj->at5fb.u32 = (uint32_t)i;
    } else {
        rec->slot.at11c = obj->at5fb.u32;
    }
    Mem_Move(slot, &rec->slot, sizeof(WeaponSlot));
    slot->at104 = (uint32_t)i;
    if ((slot->at038.u32 == slot->at108 + 1 && rec->links[slot->at108].at002.s16 == 0)
        || slot->state.s32 == -1 || slot->at020.s32 == -2)
        slot->state.u32 = 0xFFFFFFFFu;
    else
        slot->state.u32 = 1;

    if ((obj->unit)->number.u32 == g_playerSelf) {
        /* an empty slot (WEAPON_NONE): an empty name, as in Cockpit_DrawWidgets */
        const WeaponDef *wdef = Weapon_Get(slot->weaponKind.s32);
        HudObj_SetName(HUD_PANEL(3 + i), wdef != NULL ? wdef->name : "");
    }

    for (i = 0; i < 0x32; i++) {
        LinkPtr entry = LINK_AT(obj->links, (uint32_t)i);

        if (entry->at002.s16 == 0) {
            Mem_Move(entry, &rec->links[n], sizeof(GearLink));
            slot->at03c[n].u32 = (uint32_t)i;
            n++;
        }
        if (!(i < slot->at038.s32))
            break;
    }
    slot->at110 = LINK_AT(obj->links, slot->at03c[0].u32);
    obj->mountNodes[rec->slot.at11c] = NPTR(rec->node);
    obj->animKind = rec->animKind;
}
