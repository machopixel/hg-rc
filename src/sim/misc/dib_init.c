#include "fns.h"
#include "../data/records10.h"
#include "../data/dibheader.h"

/*
 * The header at 0x109e38c0 has the BITMAPINFOHEADER layout: size 40, width,
 * height (negative = top-down rows), planes 1, 8 bits per pixel, no
 * compression, all remaining fields 0.
 */
// FUNCTION: HGSIM 0x1003815f
void __cdecl Dib_InitHeader(uint32_t width, int height)
{
    DibHeader *h = &g_bitmapHeader;

    h->size = 0x28;
    h->width = width;
    h->height = 0u - (uint32_t)height;
    h->planes = 1;
    h->bitCount = 8;
    h->compression = 0;
    h->sizeImage = 0;
    h->clrUsed = 0;
    h->xPelsPerMeter = 0;
    h->yPelsPerMeter = 0;
    h->clrImportant = 0;
}
