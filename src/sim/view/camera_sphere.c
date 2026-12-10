#include "../data/modelobject.h"
#include "../world/bits_of.h"
#include "mat3x4_invert.h"
#include "../render/render_defs_3.h"
#include "../hud/render_submit.h"
#include "../data/view.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
#include "../data/state9.h"
#include "../data/records10.h"
static const float g_aimKHalfB = 0.5f;  /* (was 0x1012bcbc) */
static const float g_aimK160 = 160.0f;  /* (was 0x1012bcc0) */
static const float g_aimK16 = 16.0f;  /* (was 0x1012bcb8) */

// FUNCTION: HGSIM 0x100d2306
void __cdecl Camera_Viewport(uint8_t *cam)
{
    Camera *c = (Camera *)(void *)cam;
    float fov = c->fov.f32;
    float aspect = c->aspect.f32;
    int32_t left = c->clipLeft.s32, right = c->clipRight.s32, top = c->clipTop.s32, bottom = c->clipBottom.s32;
    int32_t half_w, half_h, i1, i2;
    float scale_y, scale_x, g;

    c->centreX.s32 = (int32_t)((uint32_t)left + (uint32_t)right + 1u) >> 1;
    c->centreY.s32 = (int32_t)((uint32_t)top + (uint32_t)bottom + 1u) >> 1;
    half_w = (int32_t)((uint32_t)right - (uint32_t)left + 1u) >> 1;
    if (half_w <= 1)
        half_w = 1;
    c->halfW.s32 = half_w;
    half_h = (int32_t)((uint32_t)bottom - (uint32_t)top + 1u) >> 1;
    if (half_h <= 1)
        half_h = 1;
    c->halfH.s32 = half_h;

    /* a NaN stays as it is in the first test and becomes 0.5 in the second */
    if (fov > g_aimK16)
        fov = 16.0f;
    if (!(fov >= g_aimKHalfB))
        fov = 0.5f;

    i1 = Render_Ftol((double)fov * (double)g_aimK16);
    g = (float)((double)fov * (double)aspect * (double)half_w / (double)half_h);
    c->fovY = g;
    i2 = Render_Ftol((double)g * (double)g_aimK16);
    if (i1 > 0x31f)
        i1 = 0x31f;
    if (i2 > 0x31f)
        i2 = 0x31f;
    c->sideX = (float)((double)fov * (double)g_fovSin[i1] + (double)g_fovCos[i1]);
    c->sideY = (float)((double)g * (double)g_fovSin[i2] + (double)g_fovCos[i2]);

    scale_x = (float)((double)half_w * (double)fov * (double)aspect);
    scale_y = (float)((double)half_w * (double)fov);
    c->nearRange.f32 = (float)((double)half_w * (double)g_aimKHalfB + (double)g_aimKOne);
    c->projScaleX.f32 = scale_y;
    c->projScaleY.f32 = scale_x;
    if (((s32a)g_effectMode) <= 0)
        g_effectMode = (uint32_t)(s32a)(1);
    c->lodScale = (float)((double)scale_y / ((double)((s32a)g_effectMode) * (double)g_aimK160));
}

// FUNCTION: HGSIM 0x100d280d
int __cdecl Camera_SphereVisible(const struct ModelObject *obj)
{
    float x, y, z, r, dx, dy, dz, depth, far_, t, u, side, w;
    double d2, far2;

    if (((s32a)g_ownMarkOn) != 0 && (obj->flags2 & 0xf0) == 0xa0)
        return 1;
    x = obj->bounds[0].world[0].f32;
    y = obj->bounds[0].world[1].f32;
    z = obj->bounds[0].world[2].f32;
    r = obj->bounds[0].radius.f32;
    if (obj->name[0] == 0x57)
        r = (float)((double)r * (double)g_aimKTwoB);
    dx = (float)((double)x - (double)g_viewProj.pos[1]);
    dy = (float)((double)y - (double)g_viewProj.pos[0]);
    dz = (float)((double)z - (double)g_viewProj.pos[2]);
    far_ = (float)((double)g_camera->farPlane.f32 + (double)r);
    d2 = (double)dx * (double)dx + (double)dy * (double)dy + (double)dz * (double)dz;
    far2 = (double)far_ * (double)far_;
    if (!(far2 >= d2))
        return 5;

    depth = (float)((double)dx * (double)g_viewProj.matrix[6] + (double)dy * (double)g_viewProj.matrix[7] + (double)dz * (double)g_viewProj.matrix[8]);
    g_objectDepth = depth;
    t = g_objectDepth;
    if (!((double)t + (double)r >= (double)g_viewProj.nearZ))
        return 4;
    if ((double)t - (double)r > (double)g_viewProj.farZ)
        return 5;

    u = (float)((double)dx * (double)g_viewProj.matrix[0] + (double)dy * (double)g_viewProj.matrix[1] + (double)dz * (double)g_viewProj.matrix[2]);
    side = g_camera->fov.f32;
    if ((Bits_OfFloat(u) & 0x80000000u) == 0)
        w = (float)(((double)side * (double)u + -(double)t) / (double)g_camera->sideX);
    else
        w = (float)((-(double)u * (double)side + -(double)t) / (double)g_camera->sideX);
    if ((double)w > (double)r)
        return 6;

    u = (float)((double)dx * (double)g_viewProj.matrix[3] + (double)dy * (double)g_viewProj.matrix[4] + (double)dz * (double)g_viewProj.matrix[5]);
    side = g_camera->fovY;
    if ((Bits_OfFloat(u) & 0x80000000u) == 0)
        w = (float)(((double)side * (double)u + -(double)t) / (double)g_camera->sideY);
    else
        w = (float)((-(double)u * (double)side + -(double)t) / (double)g_camera->sideY);
    return (double)w > (double)r ? 7 : 0;
}
