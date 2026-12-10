#include "hud_draw_8.h"
#include "../view/screen_types.h"
#include "../data/hudobject.h"
#include "../data/unitparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "hud_draw_6.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "../gear/net_on.h"
#include "camera_pop.h"
#include "hud_draw_9.h"
#include "../gear/obj_tree.h"
#include "pane_draw.h"
#include "gfx_draw.h"
#include "../data/hud.h"
#include "../data/labels.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/hud9.h"
#include "../data/consts10.h"
#include "../render/gfx_draw.h"
#include "../util/math_atan.h"
#include "../files/image_blit_2.h"
static const float g_hudK7 = 7.0f;  /* (was 0x1012b448) */
static const float g_hudK11 = 11.0f;  /* (was 0x1012b440) */
static const float g_hudK0Point0078125 = 0.0078125f;  /* (was 0x1012b444) */

/*
 * Rectangles here are the HUD surfaces' clip rectangles: dwords +4 left, +8 top, +0xc right, +0x10 bottom.
 * Floating point: every product and quotient below is rounded to double exactly where the x87 code (control
 * word 0x27f, 53-bit precision) rounds it, and to float where it stores a float, so the results are bit-exact.
 */

/* colour16 points to the 16-bit colour */
static void Line(void *surface, int32_t x1, int32_t y1, int32_t x2, int32_t y2, const u16a *colour16)
{
    W30_Line(surface, x1, y1, x2, y2, 0, *colour16);
}

/* Two images: a background, then the one of 22 (or of 14) picked by the float at +8 of the unit's record. */
// FUNCTION: HGSIM 0x100516c8
void __cdecl Hud_DrawStance(HudPtr gauge)
{
    ScreenRect *surface = gauge->pane;
    GearPtr blk = UNIT(g_playerSelf)->gearRec;
    int32_t k;

#define INFO ((blk)->unit)->control
    if ((int8_t)INFO->at059 == 0) {
        Image_BlitNamedTo(0, 0, g_hudShapeNames[0xf], (void *)(uintptr_t)(surface));
        k = Render_Ftol((double)INFO->at008.f32 * (double)g_hudK11 / (double)g_hudK0Point0078125);
        if (k < 0)
            k = 0;
        else if (k > 0x15)
            k = 0x15;
        Image_BlitNamedTo(0, 0, g_hudShapeNames[0xf + k], (void *)(uintptr_t)(surface));
    } else {
        Image_BlitNamedTo(0, 0, g_hudShapeNames[0x24], (void *)(uintptr_t)(surface));
        k = Render_Ftol((double)INFO->at008.f32 * (double)g_hudK7 / (double)g_hudK0Point0078125);
        if (k <= 0)
            k = 0;
        else if (k > 0xd)
            k = 0xd;
        Image_BlitNamedTo(0, 0, g_hudShapeNames[0x25 + k], (void *)(uintptr_t)(surface));
    }
#undef INFO
}
