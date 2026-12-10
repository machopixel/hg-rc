#ifndef HG_SIM_RENDER_PIXEL_SPLIT_H
#define HG_SIM_RENDER_PIXEL_SPLIT_H
#include <stdint.h>
#include "../gfx/pixel_split.h"

/*
 * Splits a pixel value into four bytes with per-channel tables: channel i is
 * ((pixel >> shift[i]) << (8 - bits[i])) & 0xff, shift = dwords at 0x109e38a0,
 * bits = dwords at 0x109e3890. The four bytes are returned from the top (channel
 * 0) to the bottom (channel 3).
 */
uint32_t __cdecl Pixel_Split(uint32_t pixel);

#endif
