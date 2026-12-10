/*
 * Leaf functions of HGSIM.DLL around 0x10070000..0x10080000.
 */
#ifndef HG_SIM_UNSORTED_1007_W2J_H
#define HG_SIM_UNSORTED_1007_W2J_H

#include "../util/access.h"
#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Sets up the buffers of a record: obj+0x84 = obj+0xc51, obj+0x88 = that+0x940,
 * obj+0x8c = that+0x3fc, then initialises the 8 entries of 0x128 bytes that
 * start at obj+0x84's block and the 0x24 entries of 0x24 bytes at obj+0x8c's.
 */
void __cdecl Gear_LinkControlHeaders(GearPtr obj);

#endif
