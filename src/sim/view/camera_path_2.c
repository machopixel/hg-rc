#include "camera_path_2.h"
#include "../util/access.h"
#include "../net/net_send.h"
#include "../crt/crt_c.h"
#include "../gfx/resource_load.h"
#include "../mission/objective_evaluate.h"
#include "../data/camera.h"
#include "../data/menu.h"
#include "../data/records9.h"
#include "camera_mode.h"

// FUNCTION: HGSIM 0x10044069
void __cdecl Camera_PathStart(void)
{
    g_cameraState.path.key = 0;
    g_cameraState.path.keyTime = 0;
    if (((int32_t)g_cameraState.keyCount) > 0) {
        g_cameraState.path.playing = 1;
        Camera_PathSetKey(0);
    }
}
