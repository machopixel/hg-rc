#ifndef HG_SIM_RENDER_LIGHT_DEPTH_H
#define HG_SIM_RENDER_LIGHT_DEPTH_H
#include <stdint.h>
#include "../misc/light_depth.h"

/*
 * Resets 16 slots: dwords 0x101d0980[i] = -1, 0x101d0940[i] = i and the 0x40-byte records at 0x101d0440
 * (+0 = i, +0x10, +0x3c = -1, +4, +8, +0xc, +0x1c..+0x30 = 0). Then looks for the first i below
 * [0x1015dc68] whose dword 0x109e9bac + 0x50 * i has bit 0 clear (stores i in [0x1014bd8c]); with the
 * loop counter one past it (the original keeps using the counter, so the record after the match, or the
 * count when none), [0x1014bd90] = dword 0x109e9ba8 + 0x50 * counter. SceneObj_GetPosition(that, &a, &b, &c) gives
 * three floats; the object at [0x1014bd88] gets +0x18 = 1, +0x1c/+0x20/+0x24 = a, b, c minus and
 * +0x28/+0x2c/+0x30 = a, b, c plus the float at 0x1012b9ac, +0x34/+0x38/+0x3c = 0 and +0x10 = -1.
 */
void __cdecl Slot16_ResetAll(void);

#endif
