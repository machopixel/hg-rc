#ifndef HG_SIM_WORLD_SCENEOBJ_DELETE_H
#define HG_SIM_WORLD_SCENEOBJ_DELETE_H
#include <stdint.h>
#include "../ai/ai_find.h"

/* Entry `index` of the 0x88-byte table at 0x101a2100: when its dword +0x28 is non-zero, Obj_Delete of it and the dword is cleared. */
void __cdecl SceneObj_DeleteObject(int index);

#endif
