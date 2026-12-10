#ifndef HG_SIM_FX_FX_DRAW_6_H
#define HG_SIM_FX_FX_DRAW_6_H
#include "../util/access.h"
#include <stdint.h>
#include "../libm/hg_math.h"
#include "../render/render_clip_3.h"

/*
 * For each of the 16 particles of the effect: position + node position (Node_GetPosition), projected by 0x100d2669;
 * when visible a quad (x, y) .. (x + c, y + c), c = float at 0x1012b970, to the display driver with colour
 * +0x566. Returns 0 for a null effect, else 1.
 */
int __cdecl Fx_DrawParticleQuads(FxPtr obj);

#endif
