#include "cell_for.h"
#include "camera_pop.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../util/util.h"
#include "gfx_draw.h"
#include "../data/world.h"
#include "../data/hud.h"
#include "../data/renderconst.h"
#include "../render/gfx_draw.h"

// FUNCTION: HGSIM 0x1008d4f1
void __cdecl Pane_DrawFrame(ScreenRect *bmp, int32_t colour)
{
    int32_t w = (int32_t)((uint32_t)bmp->right - (uint32_t)bmp->left);
    int32_t h = (int32_t)((uint32_t)bmp->bottom - (uint32_t)bmp->top);

#define SIDE(x0, y0, x1, y1)                                                                              \
    do {                                                                                                  \
        W30_Line(bmp, x0, y0, x1, y1, 0, g_hudColours[colour]);                 \
    } while (0)
    SIDE(0, 0, w, 0);
    SIDE(w, 0, w, h);
    SIDE(w, h, 0, h);
    SIDE(0, h, 0, 0);
#undef SIDE
}
