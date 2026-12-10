#include "../view/camera_make.h"
#include "../ai/ai_fp.h"
#include "light_set.h"
#include "../data/view.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
#include "../data/vertex.h"
#include "render_project_2.h"

// FUNCTION: HGSIM 0x1008ff68
ProjVertex *__cdecl Render_ProjectInset(ProjVertex *vertex)
{
    ProjVertex *p = vertex;
    unsigned char clip = 0;

    if (p->flags == 0) {
        int32_t x = (int32_t)((uint32_t)Render_Ftol((double)p->cam[0].f32 / (double)g_insetProjection.scale) + g_viewProj.centreX);
        int32_t y = (int32_t)(g_viewProj.clipBottom - g_viewProj.clipTop -
                              ((uint32_t)Render_Ftol((double)p->cam[1].f32 / (double)g_insetProjection.scale) + g_viewProj.centreY));

        if ((int32_t)((uint32_t)x - g_viewProj.clipLeft) < 0)
            clip |= 1;
        if ((int32_t)((uint32_t)x - g_viewProj.clipRight) > 0)
            clip |= 2;
        if ((int32_t)((uint32_t)y - g_viewProj.clipTop) < 0)
            clip |= 4;
        if ((int32_t)((uint32_t)y - g_viewProj.clipBottom) > 0)
            clip |= 8;
        p->screenX = x;
        p->screenY = y;
        p->clip = clip;
        p->flags = 1;
    }
    g_polyDraw.projClipOr |= clip;
    g_polyDraw.projClipAnd &= clip;
    if (((int32_t)g_projCount) < 0xff) {
        g_projList[((int32_t)g_projCount)] = p;
        g_projCount = g_projCount + 1;
    } else {
        g_projOk = 0;
    }
    return vertex;
}
