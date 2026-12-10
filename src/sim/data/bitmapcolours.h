/* The colour table of the windowed driver's BITMAPINFO (1.2 0x107edfc8, 0x400 bytes):
   Gdi_SetupBitmap (1.2 0x1006e530) uses its first half as 256 word palette indices (DIB_PAL_COLORS), which the port
   writes (g_identityColours); 1.2's DISPDIB driver functions (0x1006afd8 / 0x1006b134 / 0x1006b26c, dropped with the
   DISPDIB driver) wrote the whole 0x400 bytes as 256 RGB quads. The port never writes the upper half. */
#ifndef HG_SIM_DATA_BITMAPCOLOURS_H
#define HG_SIM_DATA_BITMAPCOLOURS_H

#include <stdint.h>

typedef struct BitmapColourTable {
    uint16_t indices[256];      /* +0x000: the palette indices (g_identityColours) */
    uint8_t upperHalf[0x200];   /* +0x200: written only as RGB quads by the dropped DISPDIB driver */
} BitmapColourTable;
typedef char BitmapColourTable_Size[sizeof(BitmapColourTable) == 0x400 ? 1 : -1];

#endif
