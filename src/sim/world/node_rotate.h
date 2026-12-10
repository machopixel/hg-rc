#ifndef HG_SIM_WORLD_NODE_ROTATE_H
#define HG_SIM_WORLD_NODE_ROTATE_H
#include "../util/access.h"
#include <stdint.h>
#include "../gear/node_rotate.h"

/*
 * Orientation changes of an object that keeps two quaternions (floats x, y, z, w) at obj+0x3c
 * and obj+0x7c and a flag dword at obj+0x94. Each multiplies one of them in place
 * (Quat_Multiply), clears one flag bit and sets bit 0 of the flag dword:
 *   Node_RotateLocalPre: obj+0x3c = q * obj+0x3c, clears bit 14 (0x4000)
 *   Node_RotateLocalPost: obj+0x3c = obj+0x3c * q, clears bit 14 (0x4000)
 *   Node_RotateWorldPre: obj+0x7c = q * obj+0x7c, clears bit 15 (0x8000)
 */
void __cdecl Node_RotateLocalPre(NodePtr obj, const float *q);

void __cdecl Node_RotateLocalPost(NodePtr obj, const float *q);

#endif
