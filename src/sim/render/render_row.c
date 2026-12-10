#include "mat3_mul.h"
#include "../world/bits_of.h"
#include "../hud/render_submit.h"
#include "../util/util_defs.h"
#include "../data/renderstate.h"

// FUNCTION: HGSIM 0x10052edc
int __cdecl Render_RowForX(int x, const void *p)
{
    float a = Float_OfBits(((const Camera *)(const void *)p)->matrix[1]);
    float b = Float_OfBits(((const Camera *)(const void *)p)->matrix[4]);
    float c = Float_OfBits(((const Camera *)(const void *)p)->matrix[7]);
    int dx = (int)((uint32_t)x - g_viewProj.centreX);
    double d = (double)dx * (double)a;

    d = d / (double)g_viewProj.scaleX;
    d = -(d + (double)c);
    d = d * (double)g_viewProj.scaleY;
    d = d / (double)b;
    return (int)(g_viewProj.centreY - (uint32_t)Render_Ftol(d));
}
