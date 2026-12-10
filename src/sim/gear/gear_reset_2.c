#include "../misc/fns_100d.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/views.h"
#include "../data/world.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../data/menus10.h"
#include "../data/records10.h"
#include "gear_reset_2.h"

#define U32(p) (*(uint32_t *)(uintptr_t)(p))

// FUNCTION: HGSIM 0x100d4500
void __cdecl Gear_ResetWeapons(GearPtr object)
{
    GearPtr o = object;
    int i;

    for (i = 0; i < 8; i++) {
        uint8_t *entry = (uint8_t *)(uintptr_t)(WSLOT_AT(o->slots, (uint32_t)i));

        if (U32(entry + 8) == 2 || U32(entry + 8) == 3)
            U32(entry + 8) = 1;
    }
    for (i = 0; i < 8; i++) {
        o->atbf5[i] = 0; /* not 4-aligned */
        *((uint32_t *)(((uint8_t *)g_selectWords) + ((uint32_t)i * 4))) = 0;
    }
}

// FUNCTION: HGSIM 0x100e282a
void __cdecl Wtb_SetMarkMask(uint32_t value)
{
    g_wtb.markMask = value;
}
