#include "../weapon/fx_new.h"
#include "../data/modelobject.h"
#include "../data/scenenode.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "../util/util.h"
#include "fx_new.h"
#include "fx_switch.h"
#include "vec_length.h"
#include "node_set.h"
#include "../world/node_set.h"
#include "../hud/ai_choose.h"
#include "../files/crt_f.h"
#include "../libm/hg_math.h"
#include "fx_step.h"
#include "../hud/fx_draw.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw.h"
#include "../data/effects.h"
#include "../data/pool.h"
#include "../data/renderconst.h"
#include "../data/strings9.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../util/vec_length.h"
#include "../world/node_set_3.h"

// FUNCTION: HGSIM 0x10096ac3
void __cdecl Fx_NewSmoke(uint32_t x, uint32_t y, uint32_t z, float vx, float vy, float vz)
{
    FxPtr obj;
    MdlPtr rec;
    float k = g_renderHundredB;
    float sx, sy, sz, px, py, pz;
    int i;

    /* 1.2: the tracer particle explosion instead */
    if (W32_PARTICLES()) {
        Tracer_Start(*(float *)&x, *(float *)&y, *(float *)&z, vx, vy, vz);
        return;
    }
    if (!((int32_t)(g_fxCount + 1u) < (int32_t)g_fxPool.capacity))     /* wraps like the original */
        return;
    obj = Fx_New((FxUpdateRt_Of(RT_Fx_StepMove45)), (FxDrawRt_Of(RT_Fx_DrawPixels)), 0, 0);
    if (obj == 0)
        return;
    obj->flags = 1;
    rec = (obj->node)->object;
    rec->bounds[0].radius.f32 = (float)Vec_Length(vx * k, vy * k, vz * k);
    rec->bounds[0].world[0].u32 = x;
    rec->bounds[0].world[1].u32 = y;
    rec->bounds[0].world[2].u32 = z;
    rec->bounds[0].local[0].u32 = 0;
    rec->bounds[0].local[1].u32 = 0;
    rec->bounds[0].local[2].u32 = 0;
    obj->vel[0].f32 = vx / g_render16;
    obj->vel[1].f32 = vy / g_render16;
    obj->vel[2].f32 = vz / g_render16;
    sx = vx / g_renderTen;
    sy = vy / g_renderTen;
    sz = vz / g_renderTen;
    px = sx;
    py = sy;
    pz = sz;
    Node_RelinkMovedTree(NPTR(obj->node));
    Node_SetLocalPosition(NPTR(obj->node), x, y, z);
    Node_Update(NPTR(obj->node));
    g_fxCount++;
    obj->startTime = g_simTime;
    for (i = 0; i < 10; i++) {
        FxParticle *p = &obj->points[i];

        p->flags = 1;
        px = px + sx;
        py = py + sy;
        pz = pz + sz;
        p->pos[0].f32 = px;
        p->pos[1].f32 = py;
        p->pos[2].f32 = pz;
    }
    obj->at00c = 1;
}

typedef void *(__cdecl *W10_9LoadFn)(void *name, void *key, uint32_t zero);
typedef void(__cdecl *W10_9TextFn)(uint32_t target, uint32_t x, uint32_t y, void *font, const char *text,
                                     void *colours);
typedef double(__cdecl *W10_9FmodFn)(double, double);
