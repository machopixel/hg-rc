#ifndef HG_SIM_RENDER_PALETTE_FADE_2_H
#define HG_SIM_RENDER_PALETTE_FADE_2_H
#include <stdint.h>
#include "../gear/obj_tree.h"
#include "../libm/hg_math.h"

/*
 * Fades from the palette at 0x1015e6a0 (copied to 0x109b8c00) to the 256 RGB triples of `target` in steps / 2
 * steps (steps arithmetically shifted right by one): each step writes current + truncated (k * delta) into
 * `target` and calls Gdi_SetPalette(0, 256, target) and Screen_PresentBitmap. Then [[0x1015e698]] = [0x1015e9a0].
 * Returns -1 for a null target, else 0.
 */
int32_t __cdecl Palette_FadeTo(uint8_t *target, int32_t steps);

#endif
