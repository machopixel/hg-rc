#ifndef HG_SIM_VIEW_CAMERA_POP_H
#define HG_SIM_VIEW_CAMERA_POP_H
#include <stdint.h>
#include "../hud/camera_pop.h"
#include "../libm/hg_math.h"

/*
 * Installs a camera override: saves the camera ([0x1014cae0], 0xe0 bytes), the driver block 0x1014cae8
 * (0x68 bytes), [0x1017e650] and [0x1017d14c]; places the camera at pos (x, y, z, 3 angles), selects view
 * preset `preset`, sets the projection numbers at g_insetProjection.. from `scale` and `depth`, puts two routines
 * into the driver slots 0x1014cb40/0x1014cb44 and rebuilds the camera.
 */
void __cdecl Camera_PushOverride(const uint32_t *pos, int32_t preset, int32_t scale, int32_t depth);

/* Takes back what Camera_PushOverride saved and rebuilds the camera (view preset 0). */
void __cdecl Camera_PopOverride(void);

#endif
