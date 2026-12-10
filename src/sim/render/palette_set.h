/*
 * Functions around 0x10083c45..0x1008e687.
 */
#ifndef HG_SIM_UNSORTED_1008_W5B_H
#define HG_SIM_UNSORTED_1008_W5B_H

#include <stdint.h>

#ifndef _WIN32
#define __cdecl /* the default convention on other targets */
#endif

/*
 * Copies 256 RGB triples from rgb to 0x109b8c00, converts each with Palette_ApplyVolume into 0x1015e6a0, then Gdi_SetPalette(0, 0x100,
 * 0x1015e6a0) and Screen_PresentBitmap(), and [[0x1015e698]] = [0x1015e9a0]. Returns 0.
 */
int __cdecl Palette_Set(const uint8_t *rgb);
/* For i = start .. start + count - 1 (signed): 0x100f01cc(i, (r >> 1) << 11 | g << 5 | b >> 1) with r, g, b the bytes rgb[3 * i ..]. Returns 0. */
int __cdecl Palette_SetRange(int start, int count, const uint8_t *rgb);
/* The same for i = 0 .. 0xff, with the triples at rgb. Returns 0. */
int __cdecl Palette_SetAll(const uint8_t *rgb);

#endif
