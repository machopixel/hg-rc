#include "camera_make.h"
#include "../ai/ai_fp.h"
#include "../render/light_set.h"
#include "../data/view.h"
#include "../data/pool.h"
#include "../data/renderstate.h"
#include "../data/consts9.h"
static const float g_aimKZeroD = 0.0f;  /* (was 0x1012bca8) */
static const float g_aimK255 = 255.0f;  /* (was 0x1012bcb0) */

#define COPY(dst, src) (*(uint32_t *)(dst) = (src))   /* a word copied bit for bit */

// FUNCTION: HGSIM 0x100d1f90
void __cdecl Camera_MakeCurrent(void *camera)
{
    float factor;
    float k = g_aimKZeroD;

    g_camera = (Camera *)camera;
    Light_SetLevelValue((uint32_t)(int32_t)((int16_t)g_camera->ambient));
    COPY(&g_viewProj.scaleX, g_camera->projScaleX.u32);
    COPY(&g_viewProj.scaleY, g_camera->projScaleY.u32);
    COPY(&g_viewProj.matrix[0], g_camera->matrix[0]);
    COPY(&g_viewProj.matrix[1], g_camera->matrix[1]);
    COPY(&g_viewProj.matrix[2], g_camera->matrix[2]);
    COPY(&g_viewProj.matrix[3], g_camera->matrix[3]);
    COPY(&g_viewProj.matrix[4], g_camera->matrix[4]);
    COPY(&g_viewProj.matrix[5], g_camera->matrix[5]);
    COPY(&g_viewProj.matrix[6], g_camera->matrix[6]);
    COPY(&g_viewProj.projRow2[0], *(uint32_t *)&g_viewProj.matrix[6]);
    COPY(&g_viewProj.clipRow2[0], *(uint32_t *)&g_viewProj.projRow2[0]);
    COPY(&g_viewProj.matrix[7], g_camera->matrix[7]);
    COPY(&g_viewProj.projRow2[1], *(uint32_t *)&g_viewProj.matrix[7]);
    COPY(&g_viewProj.clipRow2[1], *(uint32_t *)&g_viewProj.projRow2[1]);
    COPY(&g_viewProj.matrix[8], g_camera->matrix[8]);
    COPY(&g_viewProj.projRow2[2], *(uint32_t *)&g_viewProj.matrix[8]);
    COPY(&g_viewProj.clipRow2[2], *(uint32_t *)&g_viewProj.projRow2[2]);
    COPY(&g_viewProj.pos[1], g_camera->viewPos[0]);
    COPY(&g_viewProj.pos[0], g_camera->viewPos[1]);
    COPY(&g_viewProj.pos[2], g_camera->viewPos[2]);
    Light_SetPosition(g_camera->light[0], g_camera->light[1], g_camera->light[2], (uint32_t)(int32_t)((int16_t)g_camera->lightOn));
    COPY(&g_viewProj.nearZ, g_camera->nearRange.u32);
    COPY(&g_viewProj.clipLeft, g_camera->clipLeft.u32);
    COPY(&g_viewProj.farZ, g_camera->farPlane.u32);
    COPY(&g_viewProj.clipTop, g_camera->clipTop.u32);
    COPY(&g_viewProj.clipRight, g_camera->clipRight.u32);
    COPY(&g_viewProj.clipBottom, g_camera->clipBottom.u32);
    g_viewDepthScale = (float)(((double)g_viewProj.farZ - (double)g_viewProj.nearZ) / (double)g_aimKTwoB);
    COPY(&g_viewProj.word3c, g_camera->halfW.u32);
    COPY(&g_viewProj.word38, g_camera->halfH.u32);
    COPY(&g_viewProj.centreX, g_camera->centreX.u32);
    COPY(&g_viewProj.centreY, g_camera->centreY.u32);
    g_viewProj.projRows[0] = (float)((double)g_viewProj.scaleX * (double)g_viewProj.matrix[0]);
    COPY(&g_viewProj.clipRows[0], *(uint32_t *)&g_viewProj.projRows[0]);
    g_viewProj.projRows[1] = (float)((double)g_viewProj.scaleX * (double)g_viewProj.matrix[1]);
    COPY(&g_viewProj.clipRows[1], *(uint32_t *)&g_viewProj.projRows[1]);
    g_viewProj.projRows[2] = (float)((double)g_viewProj.scaleX * (double)g_viewProj.matrix[2]);
    COPY(&g_viewProj.clipRows[2], *(uint32_t *)&g_viewProj.projRows[2]);
    g_viewProj.projRows[3] = (float)((double)g_viewProj.scaleY * (double)g_viewProj.matrix[3]);
    COPY(&g_viewProj.clipRows[3], *(uint32_t *)&g_viewProj.projRows[3]);
    g_viewProj.projRows[4] = (float)((double)g_viewProj.scaleY * (double)g_viewProj.matrix[4]);
    COPY(&g_viewProj.clipRows[4], *(uint32_t *)&g_viewProj.projRows[4]);
    g_viewProj.projRows[5] = (float)((double)g_viewProj.scaleY * (double)g_viewProj.matrix[5]);
    COPY(&g_viewProj.clipRows[5], *(uint32_t *)&g_viewProj.projRows[5]);

    *(uint32_t *)&g_fogFactor = 0x3f800000u;
    if (g_fogDensity < k || g_fogDensity > k) {
        if (g_camera->y > k) {
            if (g_fogDensity > k)
                factor = (float)((double)g_fogDensity / (double)g_camera->y);
            else
                factor = (float)(-(double)g_fogDensity * (double)g_camera->y);
            if (!(factor >= g_fogFloor))
                COPY(&g_fogFactor, *(uint32_t *)&g_fogFloor);
            else if (factor < g_aimKOne)
                g_fogFactor = factor;
        } else if (g_fogDensity < k) {
            COPY(&g_fogFactor, *(uint32_t *)&g_fogFloor);
        }
    }
    g_fogFactor = (float)((double)g_fogFactor * (double)g_aimK255);
}
