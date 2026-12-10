#include "../world/obj_bounds.h"
#include "../data/unitparts.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../data/units.h"
#include "gearcalls.h"
#include "../util/hudobj_init.h"
#include "../fx/shot_unwatch.h"
#include "unit_alloc.h"
#include "../weapon/obj_box.h"
#include "../misc/fx_spawn.h"
#include "../weapon/cache_use.h"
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
#include "../weapon/blast_damage.h"
#include "../weapon/shot_add.h"
#include "../world/collide_segment.h"
#include "unit_clear.h"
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
#include "target_damage.h"
#include "target_update.h"
#include "../crt/str_compare.h"
#include "../misc/gearcalls.h"
#include "../util/vec_length.h"

static float BitsFloat(uint32_t u)
{
    union {
        uint32_t u;
        float f;
    } v;

    v.u = u;
    return v.f;
}

// FUNCTION: HGSIM 0x100257ec
void __cdecl Target_UpdateAll(uint32_t a, float x, float y, float z, float extra, float scale)
{
    uint32_t n = ((u32a)g_slotTableCount);

    while (n-- != 0) {
        TargetRecord *entry = TGT_AT(n);
        MdlPtr obj;
        uint32_t px, py, pz;
        float radius, dx, dy, dz, limit;

        if ((entry->flags.s16 & 4) != 0)
            continue;
        obj = SceneObj_Object((int)entry->object.u32);
        if (obj == 0)
            continue;
        radius = Obj_GetSphere(obj, &px, &py, &pz);
        dx = (float)((double)BitsFloat(px) - (double)x);
        dy = (float)((double)BitsFloat(py) - (double)y);
        dz = (float)((double)BitsFloat(pz) - (double)z);
        limit = (float)((double)radius + (double)extra);
        if (X87_LessOrUnordered(Vec_Length(dx, dy, dz), (double)limit))
            Target_Damage(a, obj, (float)((double)((s32a)g_frameTime) * (double)scale), px, py, pz);
    }
}

// FUNCTION: HGSIM 0x1002a1f2
void __cdecl Unit_AllocRecord(int index, GearInitRt init)
{
    UnitPtr rec;

    PTRTAB_SLOT(index) = 0;
    if (Unit_AllocBlock(index) == 0)
        return;
    rec = PTRTAB(index);
    Unit_ClearRecord((void *)(uintptr_t)rec);
    rec->number.u32 = (uint32_t)index;
    if ((uint32_t)index == g_playerSelf)
        rec->control = CPTR(&g_playerControls);
    else
        rec->control = CPTR(rec + 1);   /* just after the record: +0x29c (1.0 +0x2a0) */
    if (rec->control != 0)
        Mem_Fill((void *)(uintptr_t)rec->control, 0, sizeof(ControlBlock));
    if (init.id != RT_NONE)
        Gear_Init(init, index, (void *)(uintptr_t)rec);
}
