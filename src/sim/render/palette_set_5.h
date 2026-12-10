#ifndef HG_SIM_RENDER_PALETTE_SET_5_H
#define HG_SIM_RENDER_PALETTE_SET_5_H
#include <stdint.h>
#include "../world/node_free.h"

/* 0x100d3510(a, b, 0); then [0x1017e654] = a and [0x10152424] = a. */
void __cdecl Palette_SetBase(uint32_t a, uint32_t b);

#endif
