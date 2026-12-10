#include "../fx/palette_load.h"
#include "../fx/fx_switch.h"
#include "../util/util.h"
#include "../libm/hg_math.h"
#include "../hud/gfx_draw_2.h"
#include "../hud/gfx_draw.h"
#include "../data/hud.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
#include "../data/screen9.h"
#include "../data/consts10.h"
#include "../gfx/gfx_draw.h"
#include "../render/gfx_draw.h"
#include "view_transform.h"
static const float g_aimKTinyB = 1.00000001e-07f;  /* (was 0x1012bcc4) */

// FUNCTION: HGSIM 0x100d2669
int __cdecl View_TransformPoint(float *x, float *y, float *z)
{
    float dx = (float)((double)*x - (double)g_viewProj.pos[1]);
    float dy = (float)((double)*y - (double)g_viewProj.pos[0]);
    float dz = (float)((double)*z - (double)g_viewProj.pos[2]);
    float vx, vy, depth;
    int behind;
    int32_t sx, sy;
    uint32_t top;

    vx = (float)(((double)dx * (double)g_viewProj.projRows[0] + (double)dy * (double)g_viewProj.projRows[1]) +
                 (double)dz * (double)g_viewProj.projRows[2]);
    vy = (float)(((double)dx * (double)g_viewProj.projRows[3] + (double)dy * (double)g_viewProj.projRows[4]) +
                 (double)dz * (double)g_viewProj.projRows[5]);
    depth = (float)(((double)dx * (double)g_viewProj.projRow2[0] + (double)dy * (double)g_viewProj.projRow2[1]) +
                    (double)dz * (double)g_viewProj.projRow2[2]);
    *z = depth;
    if (!(depth > g_viewProj.nearZ)) {
        behind = 1;
        if ((W8z_Bits(depth) & 0x80000000u) != 0)
            depth = -depth;
        else if (!(hg_fabs((double)depth) >= (double)g_aimKTinyB))
            depth = 1.0f;
    } else {
        behind = 0;
    }
    sx = (int32_t)((uint32_t)W8z_Ftol((double)vx / (double)depth) + g_viewProj.centreX);
    top = g_viewProj.clipBottom - g_viewProj.clipTop;
    sy = (int32_t)(top - ((uint32_t)W8z_Ftol((double)vy / (double)depth) + g_viewProj.centreY));
    *x = (float)sx;
    *y = (float)sy;
    if (behind)
        return 0;
    return sx >= (int32_t)g_viewProj.clipLeft && sx <= (int32_t)g_viewProj.clipRight && sy >= (int32_t)g_viewProj.clipTop && sy <= (int32_t)g_viewProj.clipBottom;
}
