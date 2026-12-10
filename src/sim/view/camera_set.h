#ifndef HG_SIM_VIEW_CAMERA_SET_H
#define HG_SIM_VIEW_CAMERA_SET_H
#include <stdint.h>
#include "../misc/fns_100d.h"

void __cdecl Camera_SetNear(void *object, uint32_t value);

void __cdecl Camera_SetFar(void *object, uint32_t value);

void __cdecl View_SetPreset(int preset);

#endif
