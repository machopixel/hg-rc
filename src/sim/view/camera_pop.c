#include "../hud/camera_pop.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../hud/weapon_muzzle.h"
#include "../world/entry_find.h"
#include "../render/render_clip_2.h"
#include "camera_make.h"
#include "detail.h"
#include "../data/view.h"
#include "../data/views.h"
#include "../data/scene.h"
#include "../data/renderconst.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "camera_build.h"
#include "camera_pop.h"
#include "camera_set.h"
#include "view_preset.h"
static const float g_renderTwoB = 2.0f;  /* (was 0x1012b938) */

#define CAMERA ((uint8_t *)g_camera)

/* The original copies with `rep movsd`: dword by dword, upwards. */
static void CopyDwords(void *dst, const void *src, int count)
{
    u32a *d = (u32a *)dst;
    const u32a *s = (const u32a *)src;
    int i;

    for (i = 0; i < count; i++)
        d[i] = s[i];
}

// FUNCTION: HGSIM 0x1008fb20
void __cdecl Camera_PushOverride(const uint32_t *pos, int32_t preset, int32_t scale, int32_t depth)
{
    const ScreenRect *rec = &g_viewRects[preset];
    int32_t w = (int32_t)((uint32_t)rec->right - (uint32_t)rec->left + 1u);
    int32_t h;
    double t;

    g_insetProjection.scale = (float)((double)scale / (double)w);
    t = -(double)scale / (double)g_renderTwoB;
    g_insetProjection.xHigh = (float)t;
    g_insetProjection.xLow = (float)-t;
    h = (int32_t)((uint32_t)rec->bottom - (uint32_t)rec->top + 1u);
    t = (double)h * (double)g_insetProjection.scale / (double)g_renderTwoB;
    g_insetProjection.yHigh = (float)t;
    g_insetProjection.yLow = (float)-t;
    g_insetProjection.zero = 0;
    g_insetProjection.depth = (float)depth;
    g_insetSaved.value = g_keep650;
    CopyDwords(g_insetSaved.camera, CAMERA, 0x38);
    *(u32a *)&g_camera->rot[0] = pos[3];
    *(u32a *)&g_camera->rot[1] = pos[4];
    *(u32a *)&g_camera->rot[2] = pos[5];
    *(u32a *)&g_camera->x = pos[0];
    *(u32a *)&g_camera->y = pos[1];
    *(u32a *)&g_camera->z = pos[2];
    View_SetPreset(preset);
    g_camera->farPlane.u32 = Bits_OfFloat(g_insetProjection.depth);
    CopyDwords(g_insetSaved.screen, (uint8_t *)&g_renderOptions, 0x1a);
    g_renderOptions.objectFilter = OBJECT_FILTER_INSET;
    g_renderOptions.vertexProject = VERTEX_PROJECT_INSET;
    g_insetSaved.flag = g_insetOn;
    g_insetOn = 1;
    View_CameraViewport(CAMERA);
    g_camera->projScaleX.u32 = 0x3f800000u;        /* 1.0f */
    g_camera->projScaleY.u32 = g_camera->aspect.u32;
    Camera_BuildMatrix(CAMERA);
    View_SetCurrentCamera(CAMERA);
    g_pluginViewport = 0;
}

// FUNCTION: HGSIM 0x1008fd5a
void __cdecl Camera_PopOverride(void)
{
    CopyDwords((uint8_t *)&g_renderOptions, g_insetSaved.screen, 0x1a);
    CopyDwords(CAMERA, g_insetSaved.camera, 0x38);
    g_keep650 = g_insetSaved.value;
    View_PresetDefault();
    g_insetOn = g_insetSaved.flag;
    View_CameraViewport(CAMERA);
    Camera_BuildMatrix(CAMERA);
    View_SetCurrentCamera(CAMERA);
    g_pluginViewport = 0;
}
