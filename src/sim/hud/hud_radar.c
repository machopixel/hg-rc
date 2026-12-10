#include "hud_radar.h"
#include "../ai/vec_add.h"
#include <stdint.h>
#include "mat2_get.h"
#include "../weapon/gear_explode.h"
#include "../fx/vec_length.h"
#include "../world/node_world.h"
#include "../util/util.h"
#include "../world/bits_of.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/hud9.h"
#include "hud_draw_26.h"

// FUNCTION: HGSIM 0x10063415
int __cdecl Hud_RadarBox(int noDraw, uint32_t id, uint32_t x, uint32_t y, int kind)
{
    int32_t step;

    if (g_radarBox.id != id) {
        g_radarBox.x = x;
        g_radarBox.y = y;
        g_radarBox.halfW = g_screen.centreY >> 1;
        g_radarBox.halfH = g_screen.centreY >> 1;
        g_radarBox.on = 1;
        if (kind == 0)
            g_radarBox.colour = 0xc;
        else if (kind == 2)
            g_radarBox.colour = 0x14;
        else
            g_radarBox.colour = 4;
        g_radarBox.id = id;
        if (noDraw == 0)
            Hud_DrawBrackets(&g_radarBox);
        return 0;
    }
    if (noDraw != 0)
        return 0;
    if (g_radarBox.halfH > 0) {
        step = Render_Ftol((double)((s32a)g_frameTime) * (double)g_radarBox.scale);
        Hud_DrawBrackets(&g_radarBox);
        g_radarBox.halfW = (int32_t)(u32a)(((u32a)g_radarBox.halfW) - (uint32_t)step);
        g_radarBox.halfH = (int32_t)(u32a)(((u32a)g_radarBox.halfH) - (uint32_t)step);
        g_radarBox.x = x;
        g_radarBox.y = y;
    }
    return g_radarBox.delay > 0 ? 0 : 1;
}
