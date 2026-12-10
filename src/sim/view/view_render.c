#include "../world/matrix_to.h"
#include "../data/modelobject.h"
#include "../data/gearblock.h"
#include "../util/access.h"
#include "../gear/model_point.h"
#include "../world/entry_find.h"
#include "../misc/fns_1004.h"
#include "../gfx/lzw_add.h"
#include "../hud/ai_choose.h"
#include "../misc/fns_100d.h"
#include "../hud/weapon_muzzle.h"
#include "../world/bits_of.h"
#include "../weapon/damage_part.h"
#include "../render/render_draw_2.h"
#include "../render/archive_item.h"
#include "../hud/cache_load.h"
#include "../fx/palette_load.h"
#include "detail.h"
#include "../data/view.h"
#include "../data/world.h"
#include "../data/renderstate.h"
#include "../data/tables9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../hud/hud_draw_19.h"
#include "../render/scene_after.h"
#include "camera_build.h"
#include "camera_copy.h"
#include "camera_set.h"
#include "state.h"
#include "view_preset.h"
#include "view_render.h"

#define CAMERA ((uint8_t *)g_camera)

/* Sets the camera up again after its state was copied in (Camera_CopyKey): the three camera steps. */
static void CameraSteps(void)
{
    View_CameraViewport(CAMERA);
    Camera_BuildMatrix(CAMERA);
    View_SetCurrentCamera(CAMERA);
}

/*
 * Renders with a temporary camera: saves the camera state (Camera_CopyRecord) and a few globals, applies the preset,
 * sets camera +0x18 to value and copies view (whose +0x18 becomes 1) into the camera, renders the target
 * (0x100a512a) or the whole list g_visibleCells, optionally calls 0x10062b7c(extra), then restores everything.
 */
// FUNCTION: HGSIM 0x100619a0
void __cdecl View_RenderInset(int preset, uint32_t value, uint8_t *view, void *target, GearPtr extra)
{
    uint32_t saved[7];
    uint32_t keep9fc, keep18, keep650;
    CellHead *p;
    int32_t i;

    keep9fc = g_detailWord;
    g_detailWord = 0;
    keep18 = g_camera->fov.u32;
    keep650 = g_keep650;
    Camera_CopyRecord((const uint32_t *)CAMERA, saved);
    View_SetPreset(preset);
    g_camera->fov.u32 = value;
    ((Camera *)view)->fov.u32 = 1;
    Camera_CopyKey(CAMERA, view);
    CameraSteps();
    if ((g_renderOptions.skyOn != 0 || g_renderOptions.groundOn != 0) && g_renderOptions.drawMode == 0)
        Render_DrawBackground(CAMERA);
    if (target != 0) {
        Scene_DeferTreeAt((void *)(target));
    } else {
        View_VisibleCells((const float *)(CAMERA));
        for (i = 0; (p = g_visibleCells[i]) != 0; i++)
            Scene_DeferList(CELL_MODEL(p));
    }
    Scene_AfterDeferNone();
    if (extra != 0)
        Hud_DrawAimLabel(GPTR(extra), Float_OfBits(0), Float_OfBits(0), Float_OfBits(0));
    g_keep650 = keep650;
    View_PresetDefault();
    g_camera->fov.u32 = keep18;
    g_pluginViewport = 1;
    Camera_CopyKey(CAMERA, saved);
    CameraSteps();
    g_pluginViewport = 0;
    g_detailWord = keep9fc;
}
