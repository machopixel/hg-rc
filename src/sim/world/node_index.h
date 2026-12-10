#ifndef HG_SIM_WORLD_NODE_INDEX_H
#define HG_SIM_WORLD_NODE_INDEX_H
#include <stdint.h>
#include "../util/util.h"

/* Like Gear_DeferredKey over dword 0x101a1168 entries, A = *0x1017d208, B = *0x1017d204; -1 for a negative key. */
int __cdecl Node_IndexOfValue(int key);

/* Address of the 0x88-byte entry `index` of the table at 0x101a2128. */
void *__cdecl SceneObj_ObjectSlot(int index);

#endif
