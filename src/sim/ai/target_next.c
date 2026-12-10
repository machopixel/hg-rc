#include "../hud/hud_draw.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../hud/hudobj_replay.h"
#include "ai_state_2.h"
#include "../hud/hud_draw_7.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../fx/vec_length.h"
#include "../hud/weapon_muzzle.h"
#include "../hud/hud_draw_8.h"
#include "../hud/ai_choose.h"
#include "../hud/render_submit.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/weapons.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/hud.h"
#include "../hud/hudobj.h"
#include "../data/texts.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/strings9.h"
#include "target_next.h"
#include "target_step_3.h"

// FUNCTION: HGSIM 0x100cbe94
void __cdecl Target_NextVisible(void)
{
    UnitPtr unit = PTRTAB(g_playerSelf);
    uint32_t old = unit->selection.u32;
    int flag = unit->gearRec->turretMode.u32 == 1;
    uint32_t seen = 0, best = 0xffffffffu, sel;
    float bestDist = 3.4e38f;          /* 0x7f7fc99e */

    Target_StepCurrentBy(0);
    while (seen != best) {
        sel = unit->selection.u32;
        seen = sel;
        if (sel & 0x1000)
            break;
        if (!(unit->targetRange2.f32 >= bestDist)) {     /* fcomp: unordered counts as below */
            best = sel;
            bestDist = unit->targetRange2.f32;
            seen = 0;
        }
        Target_StepCurrentBy(1);
    }
    if (best == 0xffffffffu || (double)bestDist > (double)g_aimK175000) {      /* NaN is kept */
        unit->selection.u32 = old;
        if (flag)
            unit->control->at046 = 0;
        return;
    }
    unit->selection.u32 = best;
    if (Unit_ApplySelection((void *)(uintptr_t)unit) == 0) {
        unit->selection.u32 = old;
        if (flag)
            unit->control->at046 = 0;
    }
}
