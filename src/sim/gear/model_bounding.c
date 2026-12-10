#include "../world/obj_bounds.h"
#include "../data/modelobject.h"
#include "../data/targetrecord.h"
#include "../data/hudobject.h"
#include "../data/units.h"
#include "../ai/gearcalls.h"
#include "../util/hudobj_init.h"
#include "../fx/shot_unwatch.h"
#include "../ai/unit_alloc.h"
#include "../weapon/obj_box.h"
#include "../misc/fx_spawn.h"
#include "../weapon/cache_use.h"
#include "../world/obj_ray.h"
#include "animplayer_release.h"
#include "../world/light_free.h"
#include "../fx/vec_length.h"
#include "../world/node_world.h"
#include "../world/node_set_2.h"
#include "../world/sceneobj_all.h"
#include "../world/str_compare.h"
#include "../util/util.h"
#include "../util/x87_less.h"
#include "../util/access.h"
#include "../data/mesh.h"
#include "../crt/hg_winheap.h"
#include "../world/bits_of.h"
#include "../weapon/blast_damage.h"
#include "../weapon/shot_add.h"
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
#include "../world/obj_box.h"
#include "model_bounding.h"

/* The common body of Model_BoundingBox and Obj_Bounds: world picks the vertices' world positions, else their
   model-space ones. */
static void BoundingBox(MdlPtr obj, int world, float *min_x, float *max_x, float *min_y, float *max_y,
                        float *min_z, float *max_z)
{
    MeshBlock *block = obj->firstBlock;
    const SceneVertex *entry;
    uint32_t n;

    if (block == 0) {
        *(u32a *)max_z = 0;
        *(u32a *)min_z = 0;
        *(u32a *)max_y = 0;
        *(u32a *)min_y = 0;
        *(u32a *)max_x = 0;
        *(u32a *)min_x = 0;
        return;
    }
    if (obj->at09c.u32 != block->stamp) {
        MeshBlock *saved = obj->block;

        obj->block = block;
        Node_TransformMesh(obj);
        obj->block = saved;
    }
    entry = MESH_VERTS(block);
    *(u32a *)min_z = 0x7f7fc99eu;
    *(u32a *)min_y = 0x7f7fc99eu;
    *(u32a *)min_x = 0x7f7fc99eu;
    *(u32a *)max_z = 0xff7fc99eu;
    *(u32a *)max_y = 0xff7fc99eu;
    *(u32a *)max_x = 0xff7fc99eu;
    for (n = (uint32_t)(int32_t)block->vertexCount.s16; n-- != 0; entry++) {
        const HgWord (*pt)[3] = world ? &entry->world : &entry->local;

        if ((*pt)[0].f32 > *(f32a *)max_x)
            *(u32a *)max_x = (*pt)[0].u32;
        if ((*pt)[1].f32 > *(f32a *)max_y)
            *(u32a *)max_y = (*pt)[1].u32;
        if ((*pt)[2].f32 > *(f32a *)max_z)
            *(u32a *)max_z = (*pt)[2].u32;
        if (X87_LessOrUnordered((*pt)[0].f32, *(f32a *)min_x))
            *(u32a *)min_x = (*pt)[0].u32;
        if (X87_LessOrUnordered((*pt)[1].f32, *(f32a *)min_y))
            *(u32a *)min_y = (*pt)[1].u32;
        if (X87_LessOrUnordered((*pt)[2].f32, *(f32a *)min_z))
            *(u32a *)min_z = (*pt)[2].u32;
    }
}

// FUNCTION: HGSIM 0x1002fba5
void __cdecl Model_BoundingBox(MdlPtr obj, float *min_x, float *max_x, float *min_y, float *max_y, float *min_z,
                          float *max_z)
{
    BoundingBox(obj, 1, min_x, max_x, min_y, max_y, min_z, max_z);
}
