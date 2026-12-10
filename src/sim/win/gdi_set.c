#include "../sound/gdi_set.h"
#include "../../platform/picture.h"
#include "../world/hg_heap.h"
#include "../gear/gearword_low.h"
#include "../data/display.h"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "../data/records10.h"
#include "gdi_set.h"


/* Sim_1008375a (0x1008375a, the DIB section of the windowed driver) is deleted: no caller and no pointer in the DLL. */

// FUNCTION: HGSIM 0x10083cd5
int __cdecl Gdi_BitBltRect(int a, int b, int c, int d)
{
    /* the original's SetDIBitsToDevice of the rectangle (source y counted from the bottom, lines - d - 1: the same
       rows b..d of the top-down picture): the loading-screen picture (platform/picture.h). It never fails, so the
       original's error report (GetLastError) is not reached */
    *((int *)&g_blitResult) = Pic_Blit(BYTES(g_frameBuffer), (int32_t)g_renderDriver.width, (int32_t)g_renderDriver.height, a, b, a, b,
                                         c - a + 1, d - b + 1);
    return g_blitResult != g_renderDriver.height ? -1 : 0;
}

// FUNCTION: HGSIM 0x10083ebb
int __cdecl Gdi_SetPalette(int start, int count, const uint8_t *rgb)
{
    int i;

    if (rgb == 0 || start < 0 || start > 0xff || count <= 0 || count > 0x100 - start)
        return 0;
    for (i = 0; i < count; i++) {
        uint8_t *to = ((uint8_t *)(((uint8_t *)g_displayPalette) + ((uint32_t)(start + i) * 3)));

        to[0] = rgb[i * 3];
        to[1] = rgb[i * 3 + 1];
        to[2] = rgb[i * 3 + 2];
    }
    for (i = 0; i < 0x100; i++) {
        const uint8_t *from = ((uint8_t *)(((uint8_t *)g_displayPalette) + ((uint32_t)i * 3)));
        PaletteEntry *entry = &g_gdiPalette.entries[i];

        entry->red = (uint8_t)(from[0] << 2);
        entry->green = (uint8_t)(from[1] << 2);
        entry->blue = (uint8_t)(from[2] << 2);
        entry->flags = 4;   /* PC_NOCOLLAPSE */
    }
    /* the window's GDI palette (CreatePalette and SelectPalette the first time, else SetPaletteEntries; then
       RealizePalette): the loading-screen picture's palette (platform/picture.h); [0x1017b3c4] keeps a nonzero
       mark for "made" */
    if (g_displayBitmap == 0)
        g_displayBitmap = 1;
    Pic_SetPalette((g_displayPalette));
    return 1;
}

// FUNCTION: HGSIM 0x1008400d
int __cdecl Gdi_SetPaletteIf(int a, int b, const uint8_t *c, int d)
{
    (void)d;
    if (g_ddrawShown == 0)
        return -1;
    return Gdi_SetPalette(a, b, c) != 0 ? 0 : -1;
}
