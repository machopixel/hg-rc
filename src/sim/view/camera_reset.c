#include "camera_reset.h"
#include "../misc/fns_1004.h"
#include "../gfx/lzw_add.h"
#include "../gear/sound_pan.h"
#include "../fx/shot_unwatch.h"
#include "../net/hud_save.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../files/crt_f.h"
#include "../ai/audio_get.h"
#include "../ai/group_give.h"
#include "../data/camera.h"
#include "../data/netgame.h"
#include "../data/renderstate.h"
#include "../data/texts.h"
#include "../data/game9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../data/units.h"
#include "../sound/sound_pan.h"
#include "camera_copy.h"
#include "state.h"
#include "../weapon/shot_unwatch.h"
static const char g_soundZoom[16] = "AFXHDZMI";

// FUNCTION: HGSIM 0x10044909
void __cdecl Camera_ResetZoom(int flag)
{
    float before = g_camera->fov.f32;
    float after;

    if (flag != 0) {
        g_cameraState.zoom = 0x3f800000;
        g_cameraState.zoomAlt = 0x3f800000;
    }
    if (Camera_Mode() == 0)
        g_camera->fov.u32 = g_cameraState.zoom;
    else
        g_camera->fov.u32 = g_cameraState.zoomAlt;
    after = g_camera->fov.f32;
    if (before < after || before > after) {
        g_pluginViewport = 1;
        Sound_PlayNamedSlot(g_soundZoom, 0xfffff63cu, 0, 5, 0x50);
    }
}

// FUNCTION: HGSIM 0x10044c7a
void __cdecl Camera_SwitchView(void)
{
    void *record;

    if (((int32_t)g_cameraState.view) != 3) {
        g_cameraState.viewBefore = g_cameraState.view;
        Camera_CopyRecord((const uint32_t *)g_camera, (uint32_t *)&g_cameraSaved);
        g_cameraState.zoomAlt = 0x40000000;
        Camera_ResetZoom(0);
    }
    record = Shot_UnwatchMissile();
    if (record != 0) {
        Camera_CopyKey((void *)g_camera, record);
    } else {
        Camera_SetMode(((int32_t)g_cameraState.viewBefore));
        if (((int32_t)g_cameraState.viewBefore) == 2)
            Camera_CopyKey((void *)g_camera, &g_cameraSaved);
    }
}
