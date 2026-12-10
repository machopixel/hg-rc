#include "../world/obj_bounds.h"
#include "../data/fadeslot.h"
#include "../data/scenenode.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../data/units.h"
#include "../ai/gearcalls.h"
#include "../util/hudobj_init.h"
#include "shot_unwatch.h"
#include "../ai/unit_alloc.h"
#include "../weapon/obj_box.h"
#include "../misc/fx_spawn.h"
#include "../weapon/cache_use.h"
#include "../world/obj_ray.h"
#include "../gear/animplayer_release.h"
#include "../world/light_free.h"
#include "vec_length.h"
#include "../world/node_world.h"
#include "../world/node_set_2.h"
#include "../world/sceneobj_all.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../util/access.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_add.h"
#include "../world/collide_segment.h"
#include "../ai/unit_clear.h"
#include "../view/view_reset.h"
#include "../world/node_set_3.h"
#include "../world/keyboard_flush.h"
#include "palette_load.h"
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
#include "debris_alloc.h"
#include "fx_spawn_2.h"

static float BitsFloat(uint32_t u)
{
    union {
        uint32_t u;
        float f;
    } v;

    v.u = u;
    return v.f;
}

// FUNCTION: HGSIM 0x10028b90
int __cdecl Debris_Alloc(void *key, uint32_t value)
{
    DebrisRecord *entry;
    uint32_t bits;
    int i;

    if (key == 0)
        return -1;
    for (i = 0; i < 0x80; i++) {
        if (g_debris[i].object == key)
            break;
    }
    if (i == 0x80) {
        for (i = 0; i < 0x80; i++) {
            if (g_debris[i].object == 0)
                break;
        }
    }
    if (i == 0x80)
        return -1;
    Debris_Clear(i);
    g_debrisTable.entryCount = g_debrisTable.entryCount + 1;
    Node_Detach(NPTR((key)));
    entry = &g_debris[i];
    entry->value.u = value;
    entry->object = key;
    /* fld / fchs / fstp: the sign flips, and a signalling NaN comes out quiet as it does through the x87 */
    bits = ((u32a)Bits_OfFloat(g_gravity)) ^ 0x80000000u;
    if ((bits & 0x7f800000u) == 0x7f800000u && (bits & 0x7fffffu) != 0)
        bits |= 0x400000u;
    entry->fall.u = bits;
    return i;
}

