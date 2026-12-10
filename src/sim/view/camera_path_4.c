#include "../gear/gearflags_bit10.h"
#include "../util/access.h"
#include "../data/camera.h"
#include "../data/force.h"
#include "../data/gear.h"
#include "camera_path_4.h"

// FUNCTION: HGSIM 0x10044311
uint32_t __cdecl Camera_PathPlaying(void)
{
    return g_cameraState.path.playing;
}
