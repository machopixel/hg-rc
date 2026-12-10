#include "../world/obj_bounds.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../data/units.h"
#include "../ai/gearcalls.h"
#include "../util/hudobj_init.h"
#include "../fx/shot_unwatch.h"
#include "../ai/unit_alloc.h"
#include "obj_box.h"
#include "../misc/fx_spawn.h"
#include "cache_use.h"
#include "../world/obj_ray.h"
#include "../gear/animplayer_release.h"
#include "../world/light_free.h"
#include "../fx/vec_length.h"
#include "../world/node_world.h"
#include "../world/node_set_2.h"
#include "../world/sceneobj_all.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "blast_damage.h"
#include "shot_add.h"
#include "../world/collide_segment.h"
#include "../ai/unit_clear.h"
#include "../view/view_reset.h"
#include "../world/node_set_3.h"
#include "../world/keyboard_flush.h"
#include "../fx/palette_load.h"
#include "../data/effects.h"
#include "../data/shots.h"
#include "../data/debris.h"
#include "../data/input.h"
#include "../data/netgame.h"
#include "../hud/hudobj.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../fx/fx_spawn.h"
#include "../fx/fx_spawn_3.h"
#include "../render/light_free.h"
#include "../render/palette_load_2.h"
#include "shot_release.h"
#include "shot_reset.h"

// FUNCTION: HGSIM 0x10024548
void __cdecl Shot_Release(MdlPtr a, int index, int flag, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f,
                          uint32_t g)
{
    ShotRecord *rec = &g_shots[index];
    uint32_t value;

    if (rec->watched.u != 0)
        g_shotWatch.watched = 0xffffffffu;
    Node_UnlinkTree(rec->node);
    Node_UnlinkCellsTree(rec->node);
    value = rec->kindCopy.u;
    Light_Free((int)rec->light.u);
    Attach_Unlink((int)rec->shade.u);
    rec->light.u = 0xffffffffu;
    rec->shade.u = 0xffffffffu;
    if (flag != 0)
        Fx_SpawnEffect(rec->owner.u, a, value, Float_OfBits(b), Float_OfBits(c), Float_OfBits(d), e, f, g, 0, 0, 0);
    Shot_Reset(index);
}

// FUNCTION: HGSIM 0x10025f6b
uint32_t __cdecl Blast_Radius(UnitPtr obj)
{
    uint32_t twice = g_effectDefs[22].life << 1;
    uint32_t i = 0x100;

    g_shotBlast.maxRadius = 10000.0f;
    while (i-- != 0) {
        const EffectSlot *entry = &g_effectSlots[i];

        if (entry->code == 0x16 && entry->object != 0 && entry->object->object != 0) {
            g_shotBlast.maxRadius = 10000.0f;
            break;
        }
    }
    Palette_Fade(0x12, twice, 2);
    g_shotBlast.centre[0] = obj->posX.f32;
    g_shotBlast.centre[1] = obj->posY.f32;
    g_shotBlast.centre[2] = obj->posZ.f32;
    g_shotBlast.timeLeft = twice;
    g_shotBlast.radius = Float_OfBits((uint32_t)(u32a)(0));
    return Fx_SpawnSimple(0xfffffffeu, 0x16, ((uint32_t)Bits_OfFloat(g_shotBlast.centre[0])), ((uint32_t)Bits_OfFloat(g_shotBlast.centre[1])), ((uint32_t)Bits_OfFloat(g_shotBlast.centre[2])), ((uint32_t)Bits_OfFloat(g_shotBlast.centre[0])),
                        ((uint32_t)Bits_OfFloat(g_shotBlast.centre[1])), ((uint32_t)Bits_OfFloat(g_shotBlast.centre[2])));
}
