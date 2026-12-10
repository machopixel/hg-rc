#ifndef HG_SIM_VIEW_CAMERA_BUILD_H
#define HG_SIM_VIEW_CAMERA_BUILD_H
#include <stdint.h>
#include "../hud/weapon_muzzle.h"

/*
 * Builds the 12-dword block with 0x10060656 from the dwords at obj+0x10, +0xc, +0x14, +0, +4, +8, stores its
 * first nine in obj+0x54 through Mat3_Transpose and its last three dwords at obj+0x78, +0x7c, +0x80.
 */
void __cdecl Camera_BuildMatrix(void *obj);

#endif
