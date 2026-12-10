#include "archive_item.h"
#include "../data/scenenode.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../fx/vec_length.h"
#include "../world/node_turn.h"
#include "../world/world_interp.h"
#include "../data/renderconst.h"
#include "../data/hud9.h"
#include "../data/records9.h"
#include "../util/vec_length.h"
static const float g_render128 = 128.0f;  /* (was 0x1012ba7c) */

/*
 * Floating point as in world/bits_of.h: double intermediates (the x87 runs with a 53-bit mantissa), float where the
 * original stores a float, truncation through Render_Ftol.
 */

// FUNCTION: HGSIM 0x100a648c
int __cdecl Render_PlaneTest(float px, float py, float pz, float dx, float dy, float dz)
{
    float value;
    float ex, ey, ez;
    float dot;
    int16_t v;

    if (g_lighting.rotNoTranslate != 0) {
        value = (float)((double)dx * g_lighting.rotVector[1] + (double)dy * g_lighting.rotVector[2] + (double)dz * g_lighting.rotVector[0]);
    } else {
        ex = (float)((double)g_lighting.rotVector[1] - px);
        ey = (float)((double)g_lighting.rotVector[2] - py);
        ez = (float)((double)g_lighting.rotVector[0] - pz);
        if (!(W8Y_CALL_100fcb70(ex) >= g_renderTinyD) && !(W8Y_CALL_100fcb70(ey) >= g_renderTinyD)
            && !(W8Y_CALL_100fcb70(ez) >= g_renderTinyD))
            return 0x7f;
        dot = (float)((double)dx * ex + (double)dy * ey + (double)dz * ez);
        value = (float)((double)dot / Vec_Length(ex, ey, ez));
    }
    v = (int16_t)Render_Ftol((double)value * g_render128);
    if (v < -0x7f)
        v = -0x7f;
    else if (v > 0x7f)
        v = 0x7f;
    return v;
}
