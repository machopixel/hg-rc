#ifndef HG_SIM_WIN_GDI_SET_H
#define HG_SIM_WIN_GDI_SET_H
#include <stdint.h>
#include "../sound/gdi_set.h"

/* SetDIBitsToDevice of the rectangle (a, b)..(c, d) of the bitmap at dword 0x1015e9a0 (the message "GDI BitBlt Rect err" on failure); returns -1 unless all lines (dword 0x109e3d18) were drawn. */
int __cdecl Gdi_BitBltRect(int a, int b, int c, int d);

/* Copies `count` RGB triples to palette entries start.. (0x1015e6a0), rebuilds the GDI palette from all 256 (value << 2). Returns 1, or 0 for bad arguments. */
int __cdecl Gdi_SetPalette(int start, int count, const uint8_t *rgb);

/* Gdi_SetPalette(a, b, c) when the flag 0x1017b7d8 is set; 0 on success, -1 otherwise. The fourth argument is not used. */
int __cdecl Gdi_SetPaletteIf(int a, int b, const uint8_t *c, int d);

#endif
