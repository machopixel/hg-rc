#include "../gfx/resource_load.h"
#include "../data/scenenode.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../view/camera_ground.h"
#include "../view/camera_mode.h"
#include "../misc/fns.h"
#include "../net/net_dp.h"
#include "../world/node_set_3.h"
#include "../world/str_compare.h"
#include "../net/net_send.h"
#include "../ai/unit_pick.h"
#include "../hud/hud_draw_9.h"
#include "../weapon/damage_part.h"
#include "../data/camera.h"
#include "../data/input.h"
#include "../world/bits_of.h"
#include "../data/netconst.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "anim_set.h"

// FUNCTION: HGSIM 0x1004ee50
uint32_t __cdecl Anim_SetKindFlags(UnitPtr obj)
{
    GearPtr block;
    NodePtr other;
    const char *name;
    uint32_t kind = 0;

    /* (callers never pass NULL; the original then returns whatever eax held, this returns 0) */
    if (obj == 0)
        return 0;
    block = obj->gearRec;
    if (block == 0)
        return 0;   /* 1.2 left obj in eax here; never reached from the callers that use the result */
    switch (obj->kind.u32) {
    case 1:
        other = obj->node;
        name = other->name;
        if (name[0] != 'S')
            break;
        if (name[1] == 'A') {
            obj->animFlags.u32 |= 0x3000;
            kind = 0x3000;
        } else {
            obj->animFlags.u32 |= 0x2000;
            kind = 0x2000;
        }
        if ((obj->animFlags.u32 & 0xff) == 4 || (obj->animFlags.u32 & 0xff) == 5) {
            if (block->flags & 0x2000)
                obj->animFlags.u32 = (obj->animFlags.u32 & ~0xffu) | 4;
            else
                obj->animFlags.u32 = (obj->animFlags.u32 & ~0xffu) | 5;
        }
        break;
    case 9:
        obj->animFlags.u32 |= 0x1000;
        kind = 0x1000;
        if (block->stateFlags & 0x400)
            obj->animFlags.u32 = (obj->animFlags.u32 & ~0xffu) | 0x18;
        if (block->stateFlags & 0x10)
            Damage_PartDestroyed((int16_t)(block->unit)->effectNumber.u32, block, 2, 0);
        break;
    case 5:
        other = obj->node;
        name = other->name;
        if (name[1] == '1' && name[2] == '3') {
            obj->animFlags.u32 |= 0x5000;
            kind = 0x5000;
        } else if (name[1] == '6' && name[2] == '3') {
            obj->animFlags.u32 |= 0x4000;
            kind = 0x4000;
        }
        break;
    }
    return kind;
}
