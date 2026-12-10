#include "../render/camera_cull.h"
#include "../data/modelobject.h"
#include "../world/bits_of.h"
#include "../data/renderstate.h"
#include "camera_cull.h"

// FUNCTION: HGSIM 0x100d2a7b
uint32_t __cdecl Camera_CullSphere(MdlPtr obj)
{
    float radius = obj->bounds[0].radius.f32;
    float dx = (float)((double)obj->bounds[0].world[0].f32 - g_viewProj.pos[1]);
    float dy = (float)((double)obj->bounds[0].world[1].f32 - g_viewProj.pos[0]);
    float dz = (float)((double)obj->bounds[0].world[2].f32 - g_viewProj.pos[2]);
    float depth, w, u, k, limit;

    if (obj->flags.u16 & 0x1000)
        return 1;
    g_objectDepth = (float)(((double)dx * g_viewProj.matrix[6] + (double)dy * g_viewProj.matrix[7]) + (double)dz * g_viewProj.matrix[8]);
    depth = g_objectDepth;
    if (!((double)depth + radius >= g_viewProj.nearZ))
        return 4;
    w = (float)(((double)dx * g_viewProj.matrix[0] + (double)dy * g_viewProj.matrix[1]) + (double)dz * g_viewProj.matrix[2]);
    k = g_camera->fov.f32;
    if (!(Bits_OfFloat(w) & 0x80000000u))
        limit = (float)(((double)k * w + -(double)depth) / g_camera->sideX);
    else
        limit = (float)(((double)-w * k + -(double)depth) / g_camera->sideX);
    if (limit > radius)
        return 6;
    u = (float)(((double)dx * g_viewProj.matrix[3] + (double)dy * g_viewProj.matrix[4]) + (double)dz * g_viewProj.matrix[5]);
    k = g_camera->fovY;
    if (!(Bits_OfFloat(w) & 0x80000000u))
        limit = (float)(((double)k * u + -(double)depth) / g_camera->sideY);
    else
        limit = (float)(((double)-u * k + -(double)depth) / g_camera->sideY);
    if (limit > radius)
        return 7;
    return 0;
}
