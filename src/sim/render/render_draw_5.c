#include <string.h>
#include "../world/bits_of.h"
#include "../data/modelobject.h"
#include "../fx/fx_switch.h"
#include "../data/scenenode.h"
#include "render_draw_2.h"
#include "../data/units.h"
#include "../hud/render_submit.h"
#include "render_clip_2.h"
#include "../world/node_set_3.h"
#include "../fx/palette_load.h"
#include "../util/access.h"
#include "../data/vertex.h"
#include "../util/util.h"
#include "../view/detail.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "routes.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "render_submit.h"
#include "scene_draw.h"
#include "../view/view_transform.h"
static const float g_render3500 = 3500.0f;  /* (was 0x1012bab0) */

typedef float HG_MAY_ALIAS w22f;


// FUNCTION: HGSIM 0x100ad96e
void __cdecl Render_DrawItem(int32_t idx)
{
    AttachItem *item;
    NodePtr model;
    UnitPtr obj;
    float x, y, z;

    if (idx < 0 || idx >= ((int32_t)g_listCount))
        return;
    item = &g_listItems[idx];
    switch (item->kind) {
    case 1:
        if (g_hudItemsOwn == 0)
            return;
        obj = UPTR(item->source);   /* kind 1: the entry holds a unit */
        if (obj->number.u32 == g_playerSelf && g_ownMarkOn != 0)
            return;
        model = obj->node;
        if (obj->kind.u32 == 1 || obj->kind.u32 == 9) {
            x = obj->posX.f32;
            y = obj->posY.f32;
            z = obj->posZ.f32;
            View_TransformPoint(&x, &y, &z);
            if ((z > g_render3500 || obj->kind.u32 == 9) && model->object != 0)
                Render_ClipSquare(Float_OfBits(item->pos[0]), Float_OfBits(item->pos[1]), Float_OfBits(item->pos[2]),
                             model->object->bounds[0].radius.f32);
            else
                Scene_DrawNode(item, model);
        } else {
            Scene_DrawNode(item, model);
        }
        return;
    case 2:
    case 6:
        if (View_SetLights(-1) != 0)
            Render_DrawItemStar(item);
        return;
    default:
        return;
    }
}

/* one 0x58-byte clip vertex: world x / y / z at +0xc / +0x10 / +0x14, u +0x18, v +0x1c 0, +0x2c (cached vertex) 0 */
static void W22_ClipVertex(SceneVertex *v, int32_t x, int32_t y, int32_t z, uint32_t u)
{
    v->world[0].f32 = (float)x;
    v->world[2].f32 = (float)z;
    v->world[1].f32 = (float)y;
    v->uv[0].u32 = u;
    v->uv[1].u32 = 0;
    v->proj = 0;
}

// FUNCTION: HGSIM 0x100ac9ab
void __cdecl Render_DrawItemStar(AttachItem *item)
{
    /* +0..+8 and +0x31..+0x57 are never written by the original (nothing reads them) */
    SceneVertex quad[4];
    int32_t x = Render_Ftol(Float_OfBits(item->pos[0])), y = Render_Ftol(Float_OfBits(item->pos[1]));
    int32_t z = Render_Ftol(Float_OfBits(item->pos[2])), s = Render_Ftol(Float_OfBits(item->range)), h = s + s / 2;
    static const int8_t dir[4][3][2] = {
        {{1, -1}, {2, 0}, {1, 1}}, {{-1, -1}, {0, -2}, {1, -1}}, {{-1, 1}, {-2, 0}, {-1, -1}}, {{1, 1}, {0, 2}, {-1, 1}},
    };
    int32_t q, k, dx, dz;

    memset(quad, 0, sizeof(quad));
    g_projCount = 0;
    for (q = 0; q < 4; q++) {
        W22_ClipVertex(&quad[0], x, y, z, 0x41c00000u);
        for (k = 0; k < 3; k++) {
            dx = dir[q][k][0];
            dz = dir[q][k][1];
            /* +-1 is the size, +-2 the size and a half */
            W22_ClipVertex(&quad[k + 1], x + (dx == 2 ? h : dx == -2 ? -h : dx * s), y,
                           z + (dz == 2 ? h : dz == -2 ? -h : dz * s), 0x41800000u);
        }
        Render_SubmitClipped_100ac738(quad, 4);
    }
}

/* x87: an integer plus a float, rounded once to float */
static float W22_AddI(int32_t i, float f)
{
    return (float)((double)i + (double)f);
}

/* the quad of a spark: v3 (x, y), v2 (x + size, y), v1 (x + size, y + size), v0 (x, y + size); light 0xf, u 0,
   v 1.0, the given 1/z; z (+8) and the colour / +0x18 fields are left as they are (0 at entry) */
static void W22_SparkQuad(DrawVertex v[4], float x, float y, int32_t size, float rhw)
{
    int32_t a;

    v[3].x.f32 = x;
    v[3].y.f32 = y;
    v[2].x.f32 = W22_AddI(size, x);
    v[2].y.f32 = y;
    v[1].x.f32 = W22_AddI(size, x);
    v[1].y.f32 = W22_AddI(size, y);
    v[0].x.f32 = x;
    v[0].y.f32 = W22_AddI(size, y);
    for (a = 0; a < 4; a++) {
        v[a].light = 0xf;
        v[a].u.u32 = 0;
        v[a].v.u32 = 0x3f800000u;
        v[a].rhw.f32 = rhw;
    }
}

// FUNCTION: HGSIM 0x1009596a
int __cdecl Render_DrawMarkerQuad(FxPtr obj)
{
    /* z (+8) of the four plugin vertices: 0 (the original never writes it) */
    DrawVertex v[4];
    float base[3], scale[3], zero, x, y, z, x2, y2, z2;
    int32_t i, near;
    uint32_t colour;

    if (obj == 0)
        return 0;
    memset(v, 0, sizeof(v));
    Node_GetPosition(NPTR((obj->node)), (uint32_t *)(&base[0]), (uint32_t *)(&base[1]), (uint32_t *)(&base[2]));
    scale[0] = (float)((double)obj->vel[0].f32 / (double)g_renderTen);
    scale[1] = (float)((double)obj->vel[1].f32 / (double)g_renderTen);
    scale[2] = (float)((double)obj->vel[2].f32 / (double)g_renderTen);
    colour = obj->colour.u32;
    zero = 0;
    z = base[2];
    View_TransformPoint(&zero, &zero, &z);     /* the depth of the base point (x and y in one local, as in the original) */
    near = !(z > g_render20000);
    for (i = 0; i < 0x10; i++) {
        const FxParticle *p = &obj->points[i];

        x = (float)((double)p->pos[0].f32 + (double)base[0]);
        y = (float)((double)p->pos[1].f32 + (double)base[1]);
        z = (float)((double)p->pos[2].f32 + (double)base[2]);
        if (View_TransformPoint(&x, &y, &z) == 0)
            continue;
        if (near) {         /* a second, scaled point is projected too; its result is not used */
            x2 = (float)((double)p->pos[0].f32 + (double)base[0] + (double)scale[0]);
            y2 = (float)((double)p->pos[1].f32 + (double)base[1] + (double)scale[1]);
            z2 = (float)((double)p->pos[2].f32 + (double)base[2] + (double)scale[2]);
            View_TransformPoint(&x2, &y2, &z2);
        }
        W22_SparkQuad(v, x, y, 1, 1.0f);
        Render_PolyDriver(4, v, colour);
    }
    return 1;
}
