#ifndef HG_SIM_WORLD_SCENEOBJ_VALUE2C_H
#define HG_SIM_WORLD_SCENEOBJ_VALUE2C_H
#include <stdint.h>
#include "../ai/array_clear.h"

/* Of the 0x88-byte entries at 0x101a2100, returns the dword +0x2c of entry i, or 0 unless 0 <= i < the signed dword 0x1017d218. */
NodePtr __cdecl SceneObj_Value2c(int i);

#endif
