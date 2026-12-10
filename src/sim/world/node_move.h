#ifndef HG_SIM_WORLD_NODE_MOVE_H
#define HG_SIM_WORLD_NODE_MOVE_H
#include "../util/access.h"
#include <stdint.h>
#include "../gear/camera_set.h"

/* Adds dx, dy, dz to the floats at obj+0x30, +0x34, +0x38 and sets bit 0 of the dword obj+0x94. */
void __cdecl Node_MoveLocal(NodePtr obj, float dx, float dy, float dz);

#endif
