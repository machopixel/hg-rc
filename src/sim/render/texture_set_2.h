#ifndef HG_SIM_RENDER_TEXTURE_SET_2_H
#define HG_SIM_RENDER_TEXTURE_SET_2_H
#include <stdint.h>
#include "../world/model_point.h"

/*
 * Table of 14-byte entries at 0x10ac1b00 (512 entries). Fills entry a: +0 = b
 * (when b is -1, the dword at 0x1015cfe0 and the flag 0x1015cfe4 is set to 1),
 * +8 = 1, +6 = 1, +2 = 0, and +4 = 0x2d when the dword at 0x1015cfe8 is non-zero.
 * Returns 0 when a or b is outside 0..0x1ff, else 1.
 */
int __cdecl Texture_SetGroup(int a, int b);

#endif
