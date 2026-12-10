#include "../weapon/shot_add.h"
#include "../data/modelobject.h"
#include "../data/targetrecord.h"
#include "../data/units.h"
#include "../util/hudobj_init.h"
#include "../world/obj_floor.h"
#include "../weapon/cache_use.h"
#include "../world/obj_bounds.h"
#include "../world/collide_segment.h"
#include "../world/model_get.h"
#include "unit_pick.h"
#include "../gear/gear_defer.h"
#include "../files/input_free.h"
#include "debug_file.h"
#include "../fx/vec_length.h"
#include "../world/node_next.h"
#include "../world/node_world.h"
#include "../world/node_set_2.h"
#include "../world/node_set_3.h"
#include "../debug/fns.h"
#include "../weapon/weapon_set.h"
#include "../world/look_alloc.h"
#include "../fx/fx_move.h"
#include "../weapon/weapon_check.h"
#include "../world/str_compare.h"
#include "../files/crt_str.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../world/cache_dump.h"
#include "../weapon/shot_step.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_step_2.h"
#include "../gear/obj_tree.h"
#include "../world/keyboard_flush.h"
#include "../fx/palette_load.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/radio.h"
#include "../data/consts9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/crt9.h"
#include "../data/records9.h"
#include "target_damage.h"
#include "target_destroyed.h"
#include "../fx/fx_spawn_3.h"

// FUNCTION: HGSIM 0x10025aee
void __cdecl Target_Damage(uint32_t source, const struct ModelObject *hit, float dmg, uint32_t x, uint32_t y, uint32_t z)
{
    uint32_t index;
    TargetRecord *e;

    if (hit == 0)
        return;
    index = hit->level;
    e = TGT_AT(index);
    if ((e->flags.s16 & 4) != 0)
        return;
    if (e->hits.u32 == 0)
        return;
    if ((hit->flags2 & 0xf0) == 0xb0)
        e->hits.u32 = 0;
    else
        e->hits.u32 -= (uint32_t)Render_Ftol(dmg);
    e->lastHit &= 0x7fffffffu;
    e->lastHit = (uint16_t)source;
    if (e->hits.s32 > 0)
        return;
    e->hits.u32 = 0;
    if ((e->at002 & 1) != 0)
        Fx_SpawnSimple(source, 0x24, x, y, z, x, y, z);
    else if ((e->at002 & 2) != 0)
        Fx_SpawnSimple(source, 0x16, x, y, z, x, y, z);
    else if ((hit->flags2 & 0xf0) == 0xb0)
        Fx_SpawnSimple(source, 0x24, x, y, z, x, y, z);
    else
        Fx_SpawnSimple(source, 0x32, x, y, z, x, y, z);
    Target_Destroyed((int)index);
}
