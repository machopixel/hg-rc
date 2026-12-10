#include "gear_scale.h"
#include "../data/gameconfig.h"
#include "../data/gearparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../render/render_defs_3.h"
#include "../hud/render_submit.h"
#include "../data/pof.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../platform/drivers.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/consts10.h"

static void ScaleRecords(GearPtr gear, int factor)
{
    PartPtr rec = gear->parts;
    int i;

    for (i = 0; i < 0x11; i++) {
        uint32_t v;

        rec->at008.f32 = (float)((double)factor * (double)rec->at008.f32);
        v = (uint32_t)Render_Ftol(((double)rec->at008.f32 * (double)g_pofHalf + (double)rec->at000.f32 * (double)g_pofHalf) / (double)g_pof5);
        if (v > 0xffffu)
            v = 0xffffu;
        rec->at038.u32 = v;
        rec = PART_AT(rec, 1);
    }
}

// FUNCTION: HGSIM 0x1005b98c
void __cdecl Gear_ScaleDamage(int index)
{
    GearPtr gear = UNIT(index)->gearRec;
    uint32_t player = (PTRTAB(((s32a)g_playerSelf)))->group.u32;

    if (g_netActive == 0 && (PTRTAB(index))->group.u32 == player) {
        int factor; /* unset for other values of the byte, as in the original */

        switch (GAMECFG->damageLevel) {
        case 0:
            factor = 12;
            break;
        case 1:
            factor = 6;
            break;
        case 2:
            factor = 1;
            break;
        }
        ScaleRecords(gear, factor);
    } else if (g_netActive != 0) {
        /* 1.2 (0x1004e4cc): in a network game every gear's parts get x2 */
        ScaleRecords(gear, 2);
    }
}
