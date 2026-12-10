#include "../data/mesh.h"
#include "../render/render_defs.h"
#include "../data/modelobject.h"
#include "../data/gearblock.h"
#include "../ai/ai_target.h"
#include "../ai/list_for.h"
#include "../debug/debug_slot.h"
#include "../hud/ai_choose.h"
#include "../debug/mono_clear.h"
#include "../net/hud_save.h"
#include "../files/crt_str.h"
#include "../view/view.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../files/crt_f.h"
#include "obj_tree.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/sight.h"
#include "../data/weapons.h"
#include "../data/mono.h"
#include "../data/debug.h"
#include "../data/renderstate.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/crt_str_2.h"
#include "model_bound.h"
static const char g_tagENBP[8] = "ENBP";  /* ENBP (was 0x1012df24) */
static const float g_sightTwo = 2.0f;  /* (was 0x1011100c) */
static const double g_sightOneAndHalf = 1.5;  /* (was 0x10111010) */
static const float g_sightHalf = 0.5f;  /* (was 0x10111008) */

// FUNCTION: HGSIM 0x100089c6
void __cdecl Model_BoundCentre(MdlPtr obj)
{
    MeshBlock *model = (obj->firstBlock);
    uint32_t k;
    const SceneVertex *p;
    float minx, miny, minz, maxx, maxy, maxz;
    double best = 0.0;

    if (model == 0)
        return;
    k = (uint32_t)(model->vertexCount.s16 - 1);
    p = MESH_VERTS(model) + k;
    maxx = minx = p->world[0].f32;
    maxy = miny = p->world[1].f32;
    maxz = minz = p->world[2].f32;
    while (k-- != 0) {
        p = MESH_VERTS(model) + k;
        if (!(p->world[0].f32 >= minx))
            minx = p->world[0].f32;
        if (!(p->world[1].f32 >= miny))
            miny = p->world[1].f32;
        if (!(p->world[2].f32 >= minz))
            minz = p->world[2].f32;
        if (p->world[0].f32 > maxx)
            maxx = p->world[0].f32;
        if (p->world[1].f32 > maxy)
            maxy = p->world[1].f32;
        if (p->world[2].f32 > maxz)
            maxz = p->world[2].f32;
    }
    obj->bounds[0].world[0].f32 = (float)(((double)maxx + minx) * g_sightHalf);
    obj->bounds[0].local[0].u32 = obj->bounds[0].world[0].u32;
    obj->bounds[0].world[1].f32 = (float)(((double)maxy + miny) * g_sightHalf);
    obj->bounds[0].local[1].u32 = obj->bounds[0].world[1].u32;
    obj->bounds[0].world[2].f32 = (float)(((double)maxz + minz) * g_sightHalf);
    obj->bounds[0].local[2].u32 = obj->bounds[0].world[2].u32;
    k = (uint32_t)(int32_t)model->vertexCount.s16;
    while (k-- != 0) {
        double dx, dy, dz, d;

        p = MESH_VERTS(model) + k;
        dx = (double)p->world[0].f32 - obj->bounds[0].world[0].f32;
        dy = (double)p->world[1].f32 - obj->bounds[0].world[1].f32;
        dz = (double)p->world[2].f32 - obj->bounds[0].world[2].f32;
        d = dx * dx + dy * dy + dz * dz;
        if (d > best)
            best = d;
    }
    obj->bounds[0].radius.f32 = (float)W7L_SQRT_1000(best);
    if (obj->name[0] == 'w' || obj->name[0] == 'W')
        obj->bounds[0].radius.f32 = (float)((double)obj->bounds[0].radius.f32 / g_sightTwo);
    else if (Crt_StrStr(obj->name, (const char *)((uint8_t *)g_tagENBP)) != 0)
        obj->bounds[0].radius.f32 = (float)((double)obj->bounds[0].radius.f32 / g_sightOneAndHalf);
}
