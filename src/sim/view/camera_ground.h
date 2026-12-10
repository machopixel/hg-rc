/*
 * Original 0x10044420..0x1004f19d.
 */
#ifndef HG_SIM_UNSORTED_1004_W3S_H
#define HG_SIM_UNSORTED_1004_W3S_H


#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Sets up the eight records at g_cameraState.modes +0x12c, g_cameraState.modes +0xc, g_cameraState.modes +0x6c, g_cameraState.modes +0x11c, g_cameraState.modes +0x10c,
 * g_cameraState.modes +0x5c (Ramp_Start) and g_cameraState.modes +0x3c, g_cameraState.modes +0x1c (Value_MoveLinearLimited, e = 360.0f) with a = b = 0 and
 * d = 0.5, 0.5, 0.7, 1.0, 0.2, 0.2, 0.2, 1.0; stores 1.0f in 0x1015fdb4; clears the seven dwords of each
 * of the five 0x1c-byte records at g_cameraState.modes +0x7c; when the pointer-table entry selected by [0x1017b8c8] is
 * non-zero copies it to 0x1015ef14 and the selector to 0x1015ef18; then Camera_PathClearCall and
 * Camera_SetMode([0x1015ef00]).
 */
void __cdecl Camera_SetupModes(void);
/* p points to three floats: (float)(Terrain_HeightAt(p[0], p[1], p[2]) + 200.0f [0x1011157c]), returned in st(0). */
float __cdecl Camera_GroundClearance(const float *p);
/* out[i] = camera[i] - obj[0x58 + 4i] for i = 0..2, the camera being the structure [0x1014cae0] points to; returns out. */
float *__cdecl Camera_OffsetTo(UnitPtr obj, float *out);

#endif
