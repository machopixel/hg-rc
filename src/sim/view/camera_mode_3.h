#ifndef HG_SIM_VIEW_CAMERA_MODE_3_H
#define HG_SIM_VIEW_CAMERA_MODE_3_H
#include <stdint.h>
#include "../files/camera_mode.h"
#include "../libm/hg_math.h"

/* Camera path step: advances the key timer / index (g_cameraState.path +0x28, g_cameraState.path +0x10) and sets the six camera values from
 * the six key interpolators (Value_MoveTimed) plus the offsets of Camera_ModeOrbit. 0 when no path runs. */
int __cdecl Camera_PathStep(void);

/* Switches the camera mode (Camera_Mode, or 2) and runs it for this frame. */
void __cdecl Camera_Frame(void);

/* Camera mode 0 / 6: the key-driven turn rates, then the path (Camera_PathStep) or Camera_ModeOrbit on the camera. */
void __cdecl Camera_ModeFree(void);

/* Camera mode 2 (and default): moves and turns the camera by (forward, turn, side, pitch, lift as float bits). */
void __cdecl Camera_ModeMove(uint32_t f8, uint32_t fc, uint32_t f10, uint32_t f14, uint32_t f18);

#endif
