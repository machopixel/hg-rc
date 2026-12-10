#include "hud_draw_2.h"
#include "../data/units.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../hud/hud_draw_7.h"
#include "target_check.h"
#include "../data/readout.h"
#include "../data/game9.h"
#include "../data/sim9.h"

// FUNCTION: HGSIM 0x100ca670
void __cdecl Target_StepSelection(UnitPtr obj, int32_t delta, uint32_t flags)
{
    int done = 0;
    uint32_t sel;           /* left unset by the original when flags is 1 and +0x118 was -1 */
    uint32_t kind, index;
    int32_t limit, n, r;

    if (obj->number.s32 == ((s32a)g_playerSelf))
        g_targetsLocked = 0;
    if (flags == 1) {
        if (obj->navSelection.s32 == -1)
            obj->navSelection.u32 = 0x100;
        else
            sel = obj->navSelection.u32;
    } else {
        sel = obj->selection.u32;
    }
    kind = sel & 0xf00u;
    index = sel & 0xffu;
    if (delta == 0 || (sel & 0x1000u) != 0) {
        kind = 0x200;
        sel = kind;
        index = 0;
        delta = 1;
    } else {
        index += (uint32_t)delta;
    }
    limit = (int32_t)(((u32a)g_unitCount) + ((u32a)g_slotTableCount) + g_nav.count + 3u);
    for (n = 0; n < limit && !done; n++) {
        switch (kind) {
        case 0x100:
            r = Nav_Check(obj->number.s32, (int)index, flags);
            if (r == -2) {
                index = 0;
                kind = 0x200;
            } else if (r == -1) {
                index = ((u32a)g_slotTableCount) - 1u;
                kind = 0x400;
            } else if (r == 1) {
                done = 1;
            } else {
                index += (uint32_t)delta;
            }
            break;
        case 0x200:
            r = Target_CheckUnit(obj->number.s32, (int)index, flags);
            if (r == -2) {
                index = 0;
                kind = 0x400;
            } else if (r == -1) {
                index = g_nav.count - 1u;
                kind = 0x100;
            } else if (r == 1) {
                done = 1;
            } else {
                index += (uint32_t)delta;
            }
            break;
        case 0x400:
            r = Target_CheckObject(obj->number.s32, (int)index, flags);
            if (r == -2) {
                index = 0;
                kind = 0x100;
            } else if (r == -1) {
                index = ((u32a)g_unitCount) - 1u;
                kind = 0x200;
            } else if (r == 1) {
                done = 1;
            } else {
                index += (uint32_t)delta;
            }
            break;
        default:
            index = 0;
            kind = 0x200;
            break;
        }
    }
    if (done) {
        if (kind != 0x100)
            obj->selection.u32 = kind | index;
        else
            obj->navSelection.u32 = kind | index;
    } else if (kind == 0x100) {
        obj->navSelection.u32 |= 0x1000u;
    }
    if ((obj->navSelection.u32 & 0x100u) == 0 && obj->gearRec->turretMode.u32 != 0)
        obj->control->at046 = 1;
}
