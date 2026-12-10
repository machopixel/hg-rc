#ifndef HG_SIM_VIEW_CAMERA_PATH_3_H
#define HG_SIM_VIEW_CAMERA_PATH_3_H
#include <stdint.h>
#include "../gear/camera_path.h"

/*
 * Appends an entry to the ring of ten 0x1c-byte entries at g_cameraState.path +0x60 (count in the signed dword
 * g_cameraState.keyCount) while the count is below 10: +0 a, +4 b, +8 c, +0x10 d, +0xc e, +0x14 f and
 * +0x18 = (int)(g * the double at 0x10111558), the count then goes up by one.
 */
void __cdecl Camera_PathAddKey(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint32_t f, double g);

#endif
