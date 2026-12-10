#ifndef HG_SIM_RENDER_PALETTE_SET_2_H
#define HG_SIM_RENDER_PALETTE_SET_2_H
#include <stdint.h>
#include "../debug/debug_print.h"
#include "../libm/hg_math.h"

/*
 * For the 256 entries of three bytes (r, g, b) at rgb: 0x100f01cc(i, ((r >> 1) << 11) | (g << 5) | (b >> 1)).
 * Returns 0.
 */
int __cdecl Palette_SetDisplay(const uint8_t *rgb);

#endif
