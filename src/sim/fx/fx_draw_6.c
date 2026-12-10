#include "../render/render_clip_3.h"
#include "../data/vertex.h"
#include "../fx/fx_switch.h"
#include "../data/scenenode.h"
#include "../hud/render_submit.h"
#include "../render/render_clip_2.h"
#include "../render/render_take.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../util/util.h"
#include "../render/node_set.h"
#include "../world/node_set_2.h"
#include "../render/render_draw.h"
#include "palette_load.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "fx_draw_6.h"
#include "../view/view_transform.h"

#define DRIVER_POLY(n, v, f) Render_PolyDriver((int32_t)(n), (v), (f))

#define ONE 0x3f800000u

/* The fields of a 36-byte driver vertex that the particle quads set (+8, +0x14 and +0x18 stay unset). */
static void QuadVertex(DrawVertex *v, uint32_t x, uint32_t y)
{
    v->x.u32 = x;
    v->y.u32 = y;
    v->light = 0xf;
    v->u.u32 = 0;
    v->v.u32 = ONE;
    v->rhw.u32 = ONE;
}

// FUNCTION: HGSIM 0x10094d7f
int __cdecl Fx_DrawParticleQuads(FxPtr obj)
{
    uint32_t bx, by, bz;
    DrawVertex quad[4];
    uint32_t colour;
    float px, py, pz;
    int i;

    if (obj == 0)
        return 0;
    Node_GetPosition(NPTR(obj->node), &bx, &by, &bz);
    /* (the original also divides +0x56e, +0x572, +0x576 by the float at 0x1012b958 into locals it never reads) */
    colour = obj->colour.u32;
    for (i = 0; i < 0x10; i++) {
        FxParticle *p = &obj->points[i];
        float c;

        px = (float)((double)p->pos[0].f32 + (double)Float_OfBits(bx));
        py = (float)((double)p->pos[1].f32 + (double)Float_OfBits(by));
        pz = (float)((double)p->pos[2].f32 + (double)Float_OfBits(bz));
        if (View_TransformPoint(&px, &py, &pz) == 0)
            continue;
        c = g_renderOne;
        QuadVertex(&quad[3], Bits_OfFloat(px), Bits_OfFloat(py));
        QuadVertex(&quad[2], Bits_OfFloat((float)((double)px + (double)c)), Bits_OfFloat(py));
        QuadVertex(&quad[1], Bits_OfFloat((float)((double)px + (double)c)),
                   Bits_OfFloat((float)((double)py + (double)c)));
        QuadVertex(quad, Bits_OfFloat(px), Bits_OfFloat((float)((double)py + (double)c)));
        DRIVER_POLY(4, quad, colour);
    }
    return 1;
}
