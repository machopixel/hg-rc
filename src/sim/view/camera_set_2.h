#ifndef HG_SIM_VIEW_CAMERA_SET_2_H
#define HG_SIM_VIEW_CAMERA_SET_2_H
#include <stdint.h>
#include "../gear/camera_set.h"

/*
 * size is {width, height}: stores height * 1.3333334 / width in the float
 * 0x101c64e0 and in the float at +0x44 of the camera (pointer at 0x1014cae0).
 */
struct ScreenMode;
void __cdecl Camera_SetAspect(const struct ScreenMode *mode);

#endif
