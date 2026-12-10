#include "gear_close_2.h"
#include "../data/unitparts.h"
#include "../data/units.h"
#include "../data/gearblock.h"
#include "../weapon/obj_box.h"
#include "../util/access.h"
#include "../data/game9.h"
#include "../misc/misc_mounts.h"
#include "../sound/radio_send.h"

/* switches the weapon record off: the player's cockpit message by the weapon kind +4, then the closed state */
static void W9c_WeaponOff(WSlotPtr rec, int isCurrent)
{
    if (isCurrent) {
        switch (rec->weaponKind.u32) {
        case 0: case 1:
            Radio_SendOrder(0x12, 3);
            break;
        case 2: case 3: case 4:
            Radio_SendOrder(0x13, 3);
            break;
        case 5: case 7: case 0x2b:
            Radio_SendOrder(0x17, 3);
            break;
        case 6:
            Radio_SendOrder(0x1e, 3);
            break;
        case 8:
            Radio_SendOrder(0x1a, 3);
            break;
        case 9: case 10: case 11:
            Radio_SendOrder(0x1c, 3);
            break;
        case 12: case 13: case 14:
            Radio_SendOrder(0x19, 3);
            break;
        case 15: case 16: case 17: case 18: case 19: case 20:
        case 21: case 22: case 23: case 24: case 25: case 26:
            Radio_SendOrder(0x1d, 3);
            break;
        case 27: case 0x29: case 0x2a:
            Radio_SendOrder(0x1f, 3);
            break;
        case 28: case 0x26: case 0x27:
            Radio_SendOrder(0x18, 3);
            break;
        case 29: case 30: case 31: case 32:
            Radio_SendOrder(0x1b, 3);
            break;
        case 33: case 34: case 35: case 0x28:
            Radio_SendOrder(0x14, 3);
            break;
        case 36: case 0x2c:
            Radio_SendOrder(0x16, 3);
            break;
        case 37: case 0x2d:
            Radio_SendOrder(0x15, 3);
            break;
        default:
            break;
        }
    }
    rec->inUse.u32 = 0;
    rec->state.u32 = 0xffffffffu;
    rec->at114 = 1;
    rec->at020.u32 = 0xfffffffeu;
}

// FUNCTION: HGSIM 0x1006bf33
void __cdecl Gear_CloseWeapon(uint32_t unused, int32_t code, GearPtr s)
{
    int isCurrent = (s->unit)->number.s32 == ((s32a)g_playerSelf);
    WSlotPtr rec = s->slots;
    int i;

    (void)unused;
    for (i = 0; i < 8; i++, rec = WSLOT_AT(rec, 1)) {
        if (rec->weaponKind.s32 < 0)
            continue;
        if (rec->at030.s32 != code)
            continue;
        W9c_WeaponOff(rec, isCurrent);
        return;
    }
    /* Deliberate fix: no record carries the part code of a design built by 0x1005bb7a,
       so its weapon on the destroyed part is found through the part recorded at load time. */
    rec = Sim_FindWeaponMount(s, code);
    if (rec != 0) {
        W9c_WeaponOff(rec, isCurrent);
        if (g_simWeaponOffObserver != 0)
            g_simWeaponOffObserver((s->unit)->number.s32, (int32_t)(rec - s->slots), code);
    }
}
