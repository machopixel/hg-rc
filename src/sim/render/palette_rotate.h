#ifndef HG_SIM_RENDER_PALETTE_ROTATE_H
#define HG_SIM_RENDER_PALETTE_ROTATE_H
#include <stdint.h>
#include "../world/cell_relink.h"

/*
 * obj+4 points to RGB triplets, obj+8 (byte) is the first triplet, and the dword at obj+9 (unaligned)
 * the number of triplets to rotate: moves each to the place before it and the first one to the end,
 * then calls method +0x18 of the display driver table that [0x1015e688] points to with obj+4.
 */
void __cdecl Palette_Rotate(void *obj);

#endif
