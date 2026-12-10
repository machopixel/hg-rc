#include "../render/render_clip_3.h"
#include "../data/scenenode.h"
#include "../data/modelobject.h"
#include "../hud/render_submit.h"
#include "../render/render_clip_2.h"
#include "../render/render_take.h"
#include "../util/access.h"
#include "../data/mesh.h"
#include "../world/bits_of.h"
#include "../util/util.h"
#include "../render/node_set.h"
#include "../world/node_set_2.h"
#include "../render/render_draw.h"
#include "../fx/palette_load.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "model_pick.h"
static const float g_renderZeroE = 0.0f;  /* (was 0x1012ba68) */


// FUNCTION: HGSIM 0x100a4510
int __cdecl Model_PickLod(MdlPtr obj, float range)
{
    MeshBlock *lod = 0, *prev = 0, *e;
    SceneVertex *verts;
    const ModelPoly *poly;
    NodePtr node;
    SceneVertex *p;
    int32_t n;

    if (obj == 0)
        return 1;
    e = obj->firstBlock;
    if (e == 0)
        return 1;
    if (!(e->range.f32 != g_renderZeroE)) {     /* equal, or a NaN */
        lod = e;
    } else {
        for (prev = e; e != 0; e = e->next) {
            if ((double)g_camera->lodScale * (double)e->range.f32 > (double)range) {
                lod = prev;
                break;
            }
            prev = e;
        }
    }
    if (lod == 0)
        lod = prev;
    if (lod == 0)
        return 1;
    obj->block = lod;
    verts = MESH_VERTS(lod);
    if (obj->at09c.u32 != lod->stamp)
        Node_TransformMesh(obj);
    for (n = lod->vertexCount.s16, p = MESH_VERTS(lod); n-- != 0; p++) {
        p->proj = 0;
        p->clip = (uint8_t)(p->clip & 0xfb);
    }
    node = obj->owner;
    if (node != 0)
        Light_Transform((uint8_t *)(void *)&node->world);   /* its world matrix */
    else
        Light_Transform(g_identityMatrix);
    poly = MESH_POLYS(lod);
    g_objectDepthMode = obj->flags.u16 & 0x10f;
    n = lod->polyCount.s16;
    g_drawObjectWord = obj->at0b0.u32;
    while (n-- != 0) {
        Render_DrawPolygon(poly, verts);
        poly++;
        if (g_projOk == 0)
            break;
    }
    g_drawObjectWord = 0;
    obj->at0b0.u32 = 0;
    return 0;
}
