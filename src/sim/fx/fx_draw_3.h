#ifndef HG_SIM_FX_FX_DRAW_3_H
#define HG_SIM_FX_FX_DRAW_3_H
#include "../util/access.h"
#include <stdint.h>
#include "../hud/fx_draw.h"
#include "../libm/hg_math.h"

/*
 * Fills the effect pool: up to 1000 effect objects (Model_NewBlockRecord(3, 1, 0xc, &d), counted in [g_fxPool.capacity]) with
 * three point records, a record +d made of word i | 0x8000 (floats +0x14 = +0x20 = 1.0), a scene node
 * (Node_New(0, 0xc)) linked both ways, filed with Cell_FileObject, and the pool entry i at 0x10217c20 (0x57e
 * bytes, 32 particle slots of 0x2a from +0x12) cleared with +8 = i, +0x552 = node; 0x10216b80[i] = i. Stops at
 * the first failed object; [0x10215ae8] = count - 1, then Fx_BuildTables.
 */
void __cdecl Fx_FillPool(void);

/*
 * Quads of size trunc(+0x56a * 2000 / depth) (at least 1). The node position is projected once first.
 */
int __cdecl Fx_DrawQuads(FxPtr obj);

/* As Fx_DrawQuads without the first projection, each particle's own colour +0x1e and no depth in the vertices. */
int __cdecl Fx_DrawQuadsColour(FxPtr obj);

/* 10 particles: pixels (not in the high-colour mode) or quads of size [0x1012b970]. */
int __cdecl Fx_DrawPixels(FxPtr obj);

/*
 * Starts a debris effect at (x, y, z) when the pool has room ([g_fxCount] + 1 < [g_fxPool.capacity], k non-zero) and
 * the point is within the camera's range +0x40: an effect from Fx_New with speed |v| at its block +0x50,
 * its 16 particles scattered around the origin (offsets 0..9 - [0x1012b948], 0..29 - [0x1012b954]) moving at
 * k * 80 + 0..k * 80 - 1 in a random direction (sin / cos table 0x10084766), lifetime k * 181.
 */
void __cdecl Fx_NewDebris(float x, float y, float z, float vx, float vy, float vz, int32_t k);

#endif
