#include "render_screen.h"
#include "../world/bits_of.h"
#include "../hud/render_submit.h"
#include "render_defs_3.h"
#include "../data/view.h"
#include "../data/renderstate.h"

// FUNCTION: HGSIM 0x10052e60
int __cdecl Render_ScreenToPlane(int x, int y, const uint8_t *p)
{
    float fx = (float)(int32_t)((uint32_t)x - g_viewProj.centreX);
    float fy = (float)(int32_t)(g_viewProj.centreY - (uint32_t)y);
    float a = Float_OfBits(((const Camera *)(const void *)p)->matrix[1]), b = Float_OfBits(((const Camera *)(const void *)p)->matrix[4]), c = Float_OfBits(((const Camera *)(const void *)p)->matrix[7]);
    double sum = (double)fx * (double)a / (double)g_viewProj.scaleX + (double)fy * (double)b / (double)g_viewProj.scaleY;

    return sum > -(double)c;
}

// FUNCTION: HGSIM 0x10052f3a
int __cdecl Render_ScreenXForRow(int y, const uint8_t *p)
{
    int32_t fy = (int32_t)(g_viewProj.centreY - (uint32_t)y);
    double v = (double)fy * (double)Float_OfBits(((const Camera *)(const void *)p)->matrix[4]) / (double)g_viewProj.scaleY + (double)Float_OfBits(((const Camera *)(const void *)p)->matrix[7]);

    v = -v * (double)g_viewProj.scaleX / (double)Float_OfBits(((const Camera *)(const void *)p)->matrix[1]);
    return (int)((uint32_t)Render_Ftol(v) + g_viewProj.centreX);
}

// FUNCTION: HGSIM 0x10090099
int __cdecl Render_ProjectPoint(float *v)
{
    int result = 0;
    float dx = (float)((double)v[0] - (double)g_viewProj.pos[1]);
    float dy = (float)((double)v[1] - (double)g_viewProj.pos[0]);
    float dz = (float)((double)v[2] - (double)g_viewProj.pos[2]);
    float rx = (float)((double)dx * (double)g_viewProj.projRows[0] + (double)dy * (double)g_viewProj.projRows[1] + (double)dz * (double)g_viewProj.projRows[2]);
    float ry = (float)((double)dx * (double)g_viewProj.projRows[3] + (double)dy * (double)g_viewProj.projRows[4] + (double)dz * (double)g_viewProj.projRows[5]);
    float rz = (float)((double)dx * (double)g_viewProj.projRow2[0] + (double)dy * (double)g_viewProj.projRow2[1] + (double)dz * (double)g_viewProj.projRow2[2]);
    uint32_t sx, sy;

    sx = (uint32_t)Render_Ftol((double)rx / (double)g_insetProjection.scale) + g_viewProj.centreX;
    v[0] = (float)(int32_t)sx;
    sy = g_viewProj.clipBottom - g_viewProj.clipTop;
    sy -= (uint32_t)Render_Ftol((double)ry / (double)g_insetProjection.scale) + g_viewProj.centreY;
    v[1] = (float)(int32_t)sy;
    v[2] = rz;
    if ((Bits_OfFloat(rz) & 0x80000000u) == 0)
        result = (double)(int32_t)g_viewProj.clipLeft <= (double)v[0] && (double)v[0] <= (double)(int32_t)g_viewProj.clipRight &&
                 (double)(int32_t)g_viewProj.clipTop <= (double)v[1] && (double)v[1] <= (double)(int32_t)g_viewProj.clipBottom;
    return result;
}
