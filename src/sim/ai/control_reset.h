#ifndef HG_SIM_AI_CONTROL_RESET_H
#define HG_SIM_AI_CONTROL_RESET_H
#include "../util/access.h"
#include <stdint.h>
#include "../world/node_set_3.h"

/*
 * Unless obj is NULL: dword +0x4e0 = 0, 0x10047bcd(obj + 4) and 0x10047bcd(obj + 0x14) (results dropped);
 * Node_SetRotation(dword +0x490, dword +0x1c, 0, 0, 0) when +0x490 is set; when +0x48c is set: the dwords +0x70, +0x74,
 * +0x78 of the object at dword +0 become 0, dword obj+0xc, 0 and Node_SetRotation(dword +0x48c, those three, 0); finally
 * Node_Update(dword +0x48 of the object at dword +0).
 */
void __cdecl Control_Reset(GearPtr obj);

#endif
