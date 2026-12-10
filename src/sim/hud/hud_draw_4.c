#include "../files/hud_draw.h"
#include "../data/hudobject.h"
#include "../data/gearparts.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "render_submit.h"
#include "ai_choose.h"
#include "cache_load.h"
#include "gfx_draw_2.h"
#include "gfx_draw.h"
#include "../data/lang.h"
#include "../data/labels.h"
#include "../data/hud.h"
#include "../data/renderconst.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/hud9.h"
#include "../data/records10.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_shape.h"
#include "hud_draw_4.h"
#include "../render/gfx_draw.h"
static const double g_renderZeroI = 0.0;  /* (was 0x1012bae8) */
static const float g_renderThreeB = 3.0f;  /* (was 0x1012bae4) */
static const float g_renderHalfE = 0.5f;  /* (was 0x1012bae0) */

/* The resource loader and the HUD 2D library. */

// FUNCTION: HGSIM 0x100b66a0
void __cdecl Hud_DrawDamage(void)
{
    int32_t level = 0, style, i;
    int32_t divisor = 1; /* start value: non-zero, as the original saw in every call */
    GearPtr rec = UNIT(g_playerSelf)->gearRec;
    uint8_t *shape = ((uint8_t *)Cache_Load(g_hudShapeNames[0x6], (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));

    if (shape != 0) {
        W30_Shape((void *)&g_panelRects2[1], shape, 0, 0, 0);
        Name_Release((const uint32_t *)(const void *)g_hudShapeNames[0x6], (const char *)FILE_EXT(FX_SHP));
    }
    for (i = 0; i < 7; i++) {
        PartPtr seg = PART_AT(rec->parts, g_hudSegments[i].part - 1);
        char *name;

        if (divisor != 0) {
            divisor = seg->at038.s32;
            level = 15 - Render_Ftol(((double)seg->at008.f32 * (double)g_renderHalfE +
                                      (double)seg->at000.f32 * (double)g_renderHalfE) *
                                     (double)g_renderThreeB / (double)divisor);
        }
        if (level < 1)
            level = 0;
        else if (level > 15)
            level = 15;
        if (level == 15 && (double)seg->at008.f32 > g_renderZeroI)
            level = 14;
        if (level == 15)
            style = 8;
        else if (level == 0)
            style = 5;
        else if (level < 8)
            style = 7;
        else
            style = 4;
        name = g_hudShapeNames[g_hudSegments[i].name];
        shape = ((uint8_t *)Cache_Load((char *)(name), (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
        if (shape == 0)
            continue;
        if (g_hudPaletteOn != 0) {
            ScreenPoint *at = (HUD_PANEL(1))->anchor;

            Gfx_SetColourTable((const uint32_t *)g_hudPalettes[style]);
            W30_Shape((void *)&g_panelRects2[1], shape, 0, (uint32_t)at->x, (uint32_t)at->y);
            Gfx_SetColourTable((const uint32_t *)g_hudColours);
        }
        Name_Release((const uint32_t *)(const void *)g_hudShapeNames[g_hudSegments[i].name],
                     (const char *)FILE_EXT(FX_SHP));
    }
}