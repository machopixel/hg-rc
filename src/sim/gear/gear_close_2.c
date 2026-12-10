#include "gear_close.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/access.h"

// FUNCTION: HGSIM 0x1006ab0c
void __cdecl Gear_CloseJumpJets(GearPtr obj)
{
    WSlotPtr rec = obj->slots;
    int pass;

    for (pass = 0; pass < 8; pass++) {
        if (rec->weaponKind.s32 < 0) {
            rec = WSLOT_AT(rec, 1);
            continue;
        }
        if (rec->weaponKind.s32 == 0x1c || rec->weaponKind.s32 == 0x27 || rec->weaponKind.s32 == 0x26) {
            rec->inUse.u32 = 0;
            rec->state.s32 = -1;
            rec->at114 = 1;
            rec->at020.s32 = -2;
        }
    }
}
