#ifndef HG_SIM_RENDER_RENDER_INIT_H
#define HG_SIM_RENDER_RENDER_INIT_H
#include <stdint.h>
#include "../world/mono_clear.h"

/*
 * The original first made the graphics library's code writable (VirtualProtect; left out, see the C), calls 0x100a8816(0x400,
 * 0xbb8), sets [0x1017d140] = 0xb54, World_ResetCells(), stores five function addresses at 0x1014cb3c, [0x10138c84] =
 * 0xff, clears [0x1014cb18] when [0x1014cb04] or [0x1014cb08] is set and sets bit 8 of [0x1014caf8].
 */
void __cdecl Render_Init(void);

#endif
