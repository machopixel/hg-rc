#include "timer_run.h"
#include "../data/scenenode.h"
#include "../data/units.h"
#include "../misc/fns_1004.h"
#include "../core/timer_remove.h"
#include "../fx/vec_length.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../data/shots.h"
#include "../data/states.h"
#include "../data/sim9.h"
#include "group_leader_3.h"
#include "../util/vec_length.h"
static const float g_state50000 = 50000.0f;  /* (was 0x1012bbc0) */

// FUNCTION: HGSIM 0x100c476c
int __cdecl Ai_ShotsNear(UnitPtr obj)
{
    int found = 0;
    int owner = Unit_SideOf((int)obj->number.u32);
    int i;

    for (i = 0; i < 0x200; i++) {
        ShotRecord *rec = &g_shots[i];
        uint32_t px, py, pz;
        float dx, dy, dz;

        if (owner == Unit_SideOf((int)rec->owner.u) || rec->node == 0)
            continue;
        Node_GetPosition(rec->node, &px, &py, &pz);
        dx = (float)((double)obj->posX.f32 - Float_OfBits(px));
        dy = (float)((double)obj->posY.f32 - Float_OfBits(py));
        dz = (float)((double)obj->posZ.f32 - Float_OfBits(pz));
        if (Vec_Length(dx, dy, dz) > g_state50000)
            continue;
        if (((double)rec->vel[0].f * dx + (double)rec->vel[1].f * dy) + (double)rec->vel[2].f * dz > g_stateZero)
            found = 1;
    }
    return found;
}
