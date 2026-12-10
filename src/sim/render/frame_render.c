#include "../debug/frame_render.h"
#include "../data/modelobject.h"
#include "../gear/model_point.h"
#include "scene_offer.h"
#include "archive_item.h"
#include "../debug/fns.h"
#include "../misc/fns_100d.h"
#include "../hud/weapon_muzzle.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "camera_cull.h"
#include "list_move.h"
#include "../view/mat3x4_invert.h"
#include "../world/grid_quad.h"
#include "../view/detail.h"
#include "../data/view.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "routes.h"
#include "../data/state9.h"
#include "../data/view9.h"
#include "../data/records9.h"
#include "../debug/debug_mark.h"
#include "frame_render.h"
#include "scene_after.h"
#include "../view/camera_build.h"
#include "../view/camera_set.h"
#include "../world/fields.h"

#define CAMERA ((uint8_t *)g_camera)

// FUNCTION: HGSIM 0x10034ec9
void __cdecl Frame_Render(void)
{
    uint32_t saved;
    CellHead *p;
    int i;

    if (g_pluginViewport != 0) {
        View_CameraViewport(CAMERA);
        g_pluginViewport = 0;
    }
    Camera_BuildMatrix(CAMERA);
    View_SetCurrentCamera(CAMERA);
    if (g_pickOn != 0 && g_pluginPick != 0 && g_pluginIndex != -1)
        SceneObj_GetPosition(g_pluginIndex, (uint32_t *)(void *)&g_camera->light[0], (uint32_t *)(void *)&g_camera->light[1],
                     (uint32_t *)(void *)&g_camera->light[2]);
    g_monoObjectCount = 0;
    if (g_farList != 0) {
        saved = g_camera->farPlane.u32;
        Camera_SetFar(CAMERA, 0x7f7fc99eu);
        g_renderOptions.objectFilter = OBJECT_FILTER_FAR;
        Scene_DeferTree(BYTES(g_farList));
        g_monoObjectCount = g_monoObjectCount + g_polyDraw.count;
        Camera_SetFar(CAMERA, saved);
        g_renderOptions.objectFilter = OBJECT_FILTER_VIEW;
    }
    Scene_Pass();
    g_monoObjectCount = g_monoObjectCount + g_polyDraw.count;
    if (g_ownMarkOn != 0 && g_nearList != 0 && g_pluginShown != 0) {
        saved = g_camera->nearRange.u32;
        Camera_SetNear(CAMERA, 0x41000000u);
        g_renderOptions.objectFilter = OBJECT_FILTER_NEAR;
        Scene_DeferTreeAt(BYTES(g_nearList));
        g_monoObjectCount = g_monoObjectCount + g_polyDraw.count;
        Camera_SetNear(CAMERA, saved);
        g_renderOptions.objectFilter = OBJECT_FILTER_VIEW;
    }
    if (g_drawCells != 0) {
        View_VisibleCells((const float *)(CAMERA));
        for (i = 0; (p = g_visibleCells[i]) != 0; i++)
            Debug_MarkObjects(CELL_MODEL(p));
    }
    Scene_AfterDeferNone();
    View_SetPreset(0);
}
