#ifndef HG_SIM_GFX_GFX_LINE_H
#define HG_SIM_GFX_GFX_LINE_H
#include <stdint.h>
#include "../world/node_clear.h"

/*
 * Calls 0x100ef727(0x109e3e00, a, b, [0x101cc2bc], [0x101ccc6c], 0, the word table 0x101659e0 [c]). Then [0x101cc2bc] =
 * a and [0x101ccc6c] = b.
 */
void __cdecl Gfx_LineTo(uint32_t a, uint32_t b, uint32_t c);

#endif
