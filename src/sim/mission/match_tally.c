#include "../misc/match_tally.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/matchstats.h"
#include "../data/targetrecord.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "../misc/fns_1004.h"
#include "../gear/gear_scale.h"
#include "../ai/array_clear.h"
#include "../data/sim9.h"
#include "../data/view9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../ai/group_leader_3.h"
#include "match_tally.h"
#include "../world/sceneobj_value2c.h"

// FUNCTION: HGSIM 0x100e1398
void __cdecl Match_TallyStart(void)
{
    int32_t i, k;
    NodePtr rec;
    MdlPtr block;

    for (i = 0; i < g_unitCount; i++) {
        Gear_ScaleDamage(i);
        k = Unit_SideOf(i);
        if (k == 0)
            STATS->at03a += 1;
        else if (k == 1)
            STATS->at03e += 1;
        else if (k == 2)
            STATS->at03c += 1;
    }
    for (i = 0; i < g_slotTableCount; i++) {
        k = Target_SideOf(i);
        if (k == 0)
            STATS->at040 += 1;
        else if (k == 1)
            STATS->at044 += 1;
        else if (k == 2)
            STATS->at042 += 1;
        rec = SceneObj_Value2c((int)TGT_AT((uint32_t)i)->object.u32);
        if (rec != 0 && rec->object != 0) {
            block = rec->object;
            TGT_AT((uint32_t)i)->at014 = (uint32_t)Render_Ftol((double)block->bounds[0].radius.f32);
        }
    }
}
