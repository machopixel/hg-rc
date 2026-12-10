#ifndef HG_SIM_RENDER_RENDER_DRAW_6_H
#define HG_SIM_RENDER_RENDER_DRAW_6_H
#include <stdint.h>
#include "../weapon/fx_new.h"

/* Returns 0 when count < 2. Otherwise snaps the two floats +0x1c / +0x20 of each of the count 0x24-byte
 * vertices to 0.99f (when above the double 0.5 at 0x1012b9b0) or 0.01f, sets +0x18 to 0xff000000, and returns
 * Render_SubmitVerts_100068d9(index, count, verts). The fourth argument is passed on by the original but not
 * read by the callee. */
struct DrawVertex;
int __cdecl Render_DrawLines(int index, int count, struct DrawVertex *verts, uint32_t unused);

#endif
