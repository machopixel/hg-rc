#include "../gfx/pixel_split.h"
#include "../util/access.h"
#include "../data/display.h"
#include "../data/game9.h"
#include "pixel_split.h"

/* A shift count of the original is taken modulo 32 by the processor. */
static uint32_t Channel(uint32_t pixel, uint32_t shift, uint32_t bits)
{
    return ((pixel >> (shift & 31)) << ((8 - bits) & 31)) & 0xff;
}

// FUNCTION: HGSIM 0x10037680
uint32_t __cdecl Pixel_Split(uint32_t pixel)
{
    uint32_t c0 = Channel(pixel, g_screenFormat.shift[0], g_screenFormat.bits[0]);
    uint32_t c1 = Channel(pixel, g_screenFormat.shift[1], g_screenFormat.bits[1]);
    uint32_t c2 = Channel(pixel, g_screenFormat.shift[2], g_screenFormat.bits[2]);
    uint32_t c3 = Channel(pixel, g_screenFormat.shift[3], g_screenFormat.bits[3]);

    return (c0 << 24) | (c1 << 16) | (c2 << 8) | c3;
}
