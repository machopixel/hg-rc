#include "../ai/ai_set.h"
#include "../data/modelobject.h"
#include "../hud/hudobj_set_3.h"
#include "../util/access.h"
#include "../files/crt_f.h"
#include "../data/collide.h"
#include "../data/states.h"
#include "../data/readout.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
#include "obj_on.h"
#include "world_chunk_2.h"

// FUNCTION: HGSIM 0x100c312c
int __cdecl Obj_OnSteepGround(MdlPtr obj)
{
    if (Obj_HasContactPoint(obj) != 0) {
        /* the original also calls fabs and compares with 1e-7f, then stores [g_collide.push[1]] over itself: both outcomes are the same */
        (void)SIM_FABS_C((double)g_collide.push[1].f);
        if (g_collide.push[1].f >= g_state0Point766)
            return 1;
    }
    return (obj->flags2 & 0xf0) == 0x50;
}
