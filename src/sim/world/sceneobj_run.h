#ifndef HG_SIM_WORLD_SCENEOBJ_RUN_H
#define HG_SIM_WORLD_SCENEOBJ_RUN_H
#include <stdint.h>
#include "../files/array_binary.h"

/* Timer_RunAll on the list head at 0x101a2184 + 0x88 * n. */
void __cdecl SceneObj_RunTimers(int n);

#endif
