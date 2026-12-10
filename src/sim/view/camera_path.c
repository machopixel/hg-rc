#include "camera_path.h"
#include "../world/str_compare.h"
#include "../util/access.h"
#include "../data/camera.h"
#include "../data/netgame.h"
#include "../data/state9.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "../crt/str_compare.h"

// FUNCTION: HGSIM 0x10044255
void __cdecl Camera_PathClear(void)
{
    Mem_Fill(g_cameraState.path.keys, 0, sizeof(g_cameraState.path.keys));
    g_cameraState.keyCount = 0;
    g_cameraState.path.key = 0;
    g_cameraState.path.keyTime = 0;
    g_cameraState.path.playing = 0;
}

// FUNCTION: HGSIM 0x10043f10
void __cdecl Camera_PathClearCall(void)
{
    Camera_PathClear();
}
