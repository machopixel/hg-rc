#include "camera_pop.h"
#include "../view/screen_types.h"
#include "../menu/rect_scale.h"
#include "pane_fit.h"
#include "../core/game_pause.h"
#include "../util/access.h"
#include "gfx_draw_2.h"
#include "../crt/crt_c.h"
#include "../data/effects.h"
#include "../data/display.h"
#include "../data/fxdata.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../gfx/gfx_draw.h"
#include "../util/math_slope.h"

// FUNCTION: HGSIM 0x1008e266
int32_t *__cdecl Pane_BorderPoint(const ScreenRect *rect, const int32_t *pt, int32_t *out)
{
    int32_t half[2];
    uint32_t mode = 0;
    int32_t dx, dy;
    /*
     * Math_SlopeOrOne leaves the slope unwritten when dx is about 0; the original then passes an unset local,
     * which Pane_FitRatio does not read in that case (modes 4 to 7 do not use it).
     */
    float slope = 0.0f;

    half[0] = (int32_t)((uint32_t)rect->right - (uint32_t)rect->left + 1u) >> 1;
    half[1] = (int32_t)((uint32_t)rect->bottom - (uint32_t)rect->top + 1u) >> 1;
    dx = (int32_t)((uint32_t)half[0] - (uint32_t)pt[0]);
    if (dx >= 0)
        mode |= 1;
    dy = (int32_t)((uint32_t)half[1] - (uint32_t)pt[1]);
    if (dy >= 0)
        mode |= 2;
    mode = (mode & ~4u) | (((uint32_t)Math_SlopeOrOne((float)dx, (float)dy, &slope) & 1u) << 2);
    Pane_FitRatio(half, mode, slope, out);
    return out;
}
