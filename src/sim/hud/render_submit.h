/*
 * Projection, clipping and vertex-block code of the renderer-facing path.
 * These functions did their floating-point work on the x87 stack;
 * here it is done in double, so a result can differ from the original in the
 * last bits of a float (never in a truncation to int, see Render_Ftol).
 *
 * Vertex types used below (offsets proven by the code):
 *   scene vertex (0x58 bytes, array handed to Render_ClipPolygon):
 *     +0x0c,+0x10,+0x14 world x,y,z   +0x20,+0x24,+0x28 camera x,y,z (output)
 *     +0x30 byte: 0 inside, 1 nearer than the near plane, 2 beyond the far plane
 *   projected vertex (0x40 bytes, from the pool at 0x1017d174):
 *     +0x00,+0x04,+0x08 camera x,y,z   +0x18,+0x1c screen x,y (whole pixels)
 *     +0x28 clip bits (1 left, 2 right, 4 top, 8 bottom)   +0x29 bit 0 = projected
 *   plugin vertex (36 bytes): x, y, z, 1/z, int at +0x10 (light), r,g,b,a bytes at
 *     +0x14..+0x17, fog dword at +0x18 (top byte), u, v at +0x1c,+0x20
 * The plugin's Render (slot 0x109e3d30) is called through the slot like the
 * original; see docs/renderer.
 */
#ifndef HG_SIM_RENDER_W2N_H
#define HG_SIM_RENDER_W2N_H

#include <stddef.h>
#include <stdint.h>

#include "../render/plugindisp_refresh.h"

/*
 * The runtime's float-to-int truncation (0x100fcb08, x87 FISTP with round
 * toward zero, low 32 bits of the 64-bit result). Out of range values and NaN
 * give 0 there (the 64-bit "integer indefinite" is 0x8000000000000000).
 */
static inline int32_t Render_Ftol(double d)
{
    if (!(d >= -9223372036854775808.0 && d < 9223372036854775808.0))
        return 0;
    return (int32_t)(uint32_t)(uint64_t)(int64_t)d;
}
extern int g_renderSubpixelOff;

#endif
