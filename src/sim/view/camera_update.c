#include "../debug/camera_update.h"
#include "../data/vertex.h"
#include "../render/render_modes.h"
#include "../render/render_defs.h"
#include "../hud/render_submit.h"
#include "../util/access.h"
#include "../util/util.h"
#include "../gear/model_point.h"
#include "../world/node_turn.h"
#include "../misc/fns_100d.h"
#include "../hud/weapon_muzzle.h"
#include "../world/bits_of.h"
#include "../gear/light_shade.h"
#include "../render/render_draw_2.h"
#include "detail.h"
#include "../data/collide.h"
#include "../data/renderstate.h"
#include "../render/routes.h"
#include "../render/plugin.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../render/scene_after.h"
#include "../render/scene_flush.h"
#include "camera_build.h"
#include "camera_set.h"
#include "camera_update.h"

/* Lighting helpers: the vertex shader writes +0x3c of every vertex in the list, the other answers a level. */
typedef void(__cdecl *W9hShadeFn)(uint8_t *obj, uint32_t b, uint32_t *list, uint32_t level);
typedef int32_t(__cdecl *W9hLightFn)(uint8_t *obj, uint32_t b, uint32_t c, uint32_t d);
/* Camera functions: (camera). */
typedef void(__cdecl *W9hCameraFn)(void *camera);
/* The display driver's polygon routine stored in dword 0x1014cb4c: (vertex count, 0x24-byte vertices, flags). */
typedef void(__cdecl *W9hDrawFn)(uint32_t count, void *vertices, uint32_t flags);


// FUNCTION: HGSIM 0x100352d5
// FUNCTION: HGSIM12 0x1002a195
void __cdecl Camera_Update(void)
{
    DrawVertex quad[4];

    if (g_pluginViewport != 0) {
        View_CameraViewport(((uint8_t *)g_camera));
        g_pluginViewport = 0;
    }
    Camera_BuildMatrix(((uint8_t *)g_camera));
    View_SetCurrentCamera(((uint8_t *)g_camera));
    if (g_renderOptions.skyClear != 0 || g_renderOptions.drawMode != 0 || ((u32a)g_gameMode) == 4) {
        /* (0,0) (639,0) (639,479) (0,479) as floats in x, y and again in u, v (+0x1c, +0x20); +0x10 = 7,
           +0x18 = 0xff000000; the other fields are left unset like the original does */
        quad[0].x.u32 = 0;
        quad[0].u.u32 = 0;
        quad[0].y.u32 = 0;
        quad[0].v.u32 = 0;
        quad[1].x.u32 = 0x441fc000;
        quad[1].u.u32 = 0x441fc000;
        quad[1].y.u32 = 0;
        quad[1].v.u32 = 0;
        quad[2].x.u32 = 0x441fc000;
        quad[2].u.u32 = 0x441fc000;
        quad[2].y.u32 = 0x43ef8000;
        quad[2].v.u32 = 0x43ef8000;
        quad[3].x.u32 = 0;
        quad[3].u.u32 = 0;
        quad[3].y.u32 = 0x43ef8000;
        quad[3].v.u32 = 0x43ef8000;
        quad[0].light = 7;
        quad[0].specular = 0xff000000;
        quad[1].light = 7;
        quad[1].specular = 0xff000000;
        quad[2].light = 7;
        quad[2].specular = 0xff000000;
        quad[3].light = 7;
        quad[3].specular = 0xff000000;
        Render_PolyDriver(4, quad, g_backdropColour);
    } else if (g_renderOptions.skyOn != 0 || g_renderOptions.groundOn != 0) {
        Render_DrawBackground(((uint8_t *)g_camera));
    }
    /* 1.2 (0x1002a195): render state 0xc (1.0's 0xd: the depth buffer cleared) after the background and sky, before
       the world, unless the display kind [0x1014cb1c] is 1 - the sky stays behind the scene on a Voodoo */
    if (g_renderOptions.drawMode != 1)
        SetState(RENDER_STATE_CLEAR_DEPTH, 1);
    Scene_FlushDeferred();
    Scene_AfterDeferNone();
    View_SetPreset(0);
}
