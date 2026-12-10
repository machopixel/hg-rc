#include "../gear/camera_path.h"
#include "../misc/fns_1004.h"
#include "../world/bits_of.h"
#include "../data/camera.h"
#include "../data/netconst.h"
#include "../data/gear.h"
#include "camera_path_3.h"

// FUNCTION: HGSIM 0x10044296
void __cdecl Camera_PathAddKey(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, double g)
{
    if (((int32_t)g_cameraState.keyCount) < 10) {
        CameraKey *entry = &g_cameraState.path.keys[g_cameraState.keyCount];

        entry->x = a;
        entry->y = b;
        entry->z = c;
        entry->angle1 = d;
        entry->angle0 = e;
        entry->angle2 = f;
        entry->ticks = Render_Ftol(g * g_net181);
        g_cameraState.keyCount = g_cameraState.keyCount + 1;
    }
}
