#include "../render/light_set_2.h"
#include "../data/screenmode.h"
#include "../misc/math_abs.h"
#include "../data/scene.h"
#include "../data/renderstate.h"
#include "../data/records9.h"
#include "../crt/math_abs.h"
#include "screen_nearest.h"

// FUNCTION: HGSIM 0x100ab89a
void __cdecl Screen_NearestMode(const struct ScreenMode *mode)
{
    int32_t best = 7;
    int32_t i;

    for (i = 0; i < 3; i++) {
        int32_t dx = (int32_t)((uint32_t)g_hudPoints[i].x - (mode->width - 1u));
        int32_t dy = (int32_t)((uint32_t)g_hudPoints[i].y - (mode->height - 1u));
        int32_t sum = (int32_t)((uint32_t)Math_AbsInt_100fd100(dx) + (uint32_t)Math_AbsInt_100fd100(dy));

        if (sum < best) {
            best = sum;
            /* fix: the 1024x768 entry (i 2) gives the 640x480 preset 1. The original took preset 2, for which the
               HUD's per-preset tables hold no set: the rects, boxes and labels read the next table's data and a
               label write lands past the label table; the HUD stays laid out at
               640x480 at any resolution */
            g_language = (uint32_t)(i == 2 ? 1 : i);
        }
    }
}
