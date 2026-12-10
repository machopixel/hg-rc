#ifndef HG_SIM_FX_FX_DRAW_7_H
#define HG_SIM_FX_FX_DRAW_7_H
#include <stdint.h>
#include "../render/render_draw_2.h"

/*
 * The spark ring of a polygon: the bounding box of its count vertices (0x24 bytes each, x / y floats) gives a centre
 * (each axis: _ftol of max + min, halved). Two of its vertices, from [0x1017d110] modulo count, each give four
 * sparks: white or blue (0x1009c929(100) < 50), +0x10 = 0xff, +0x18 = 0xff000000, z / rhw / u / v from the vertex,
 * and the position the centre plus 0x1009c929(2) for the first, the vertex plus 0x1009c929(5) for the others. The
 * eight go to the renderer [0x109e3d30] as lines (mode 0x10, surface 0x109e3dc0); [0x1017d110] then counts up. (The
 * original's line strip without the renderer is not part of the port.)
 *
 * Deviation: the texture record handed with the lines is {0, 0x40}; the original never writes
 * its second dword (0x40 in every watched call), and the vertex alpha bytes +0x17, which it never writes either, are 0.
 * Neither renderer reads them for mode 0x10.
 */
struct DrawVertex;
void __cdecl Fx_DrawSparkRing(int32_t count, struct DrawVertex *verts);

#endif
