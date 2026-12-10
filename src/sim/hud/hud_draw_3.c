#include "hud_draw_2.h"
#include "../data/hudobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../util/access.h"
#include "../world/bits_of.h"
#include "render_submit.h"
#include "../misc/fns_1004.h"
#include "hud_draw_9.h"
#include "ai_choose.h"
#include "../files/crt_f.h"
#include "cache_load.h"
#include "gfx_draw.h"
#include "../data/range.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/labels.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/sim9.h"
#include "../data/screen9.h"
#include "../data/view9.h"
#include "../data/hud9.h"
#include "../data/strings10.h"
#include "../ai/group_leader_3.h"
#include "../crt/crt_f_4.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../render/gfx_draw.h"
static const char g_strFmtDB[4] = "%d";  /* %d (was 0x10145044) */
static const float g_compassTurn = 360.0f;
static const float g_compassStep = 10.0f;

/* The resource loader, sprintf and the HUD 2D library. */

static void W12C_Release(const void *name, const char *set)
{
    Name_Release((const uint32_t *)name, set);
}

static void W12C_Rotated(void *canvas, const void *shape, int32_t angle)
{
    ScreenPoint *at = (HUD_PANEL(24))->anchor;

    Hud_BuildRadarImage((void *)(canvas), (const void *)(shape), 0, at->x, at->y, (uint8_t *)g_radarImage.block, (uint32_t)angle,
                 0x10000, 0x10000, 0);
}

// FUNCTION: HGSIM 0x10064364
void __cdecl Hud_DrawCompass(float yaw, float pitch)
{
    ScreenRect *canvas = (HUD_PANEL(24))->pane;
    float heading = 0.0f; /* start value: the heading text without the dial */
    uint8_t *shape, *font;
    uint32_t target;
    UnitPtr self;
    char text[8];

    shape = ((uint8_t *)Cache_Load(g_hudShapeNames[0x1], (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
    if (shape != 0) {
        heading = (float)(Render_Ftol((double)g_compassTurn - (double)yaw) % 360);
        W12C_Rotated(canvas, (const void *)shape, Render_Ftol((double)heading * (double)g_compassStep));
        W12C_Release(g_hudShapeNames[0x1], FILE_EXT(FX_SHP));
    }
    shape = ((uint8_t *)Cache_Load(g_hudShapeNames[0x0], (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
    if (shape != 0) {
        W30_Shape((void *)(canvas), shape, 0, 0, 0);
        W12C_Release(g_hudShapeNames[0x0], FILE_EXT(FX_SHP));
    }
    shape = ((uint8_t *)Cache_Load(g_hudShapeNames[0x2], (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
    if (shape != 0) {
        UnitPtr unit = PTRTAB(g_playerSelf);

        if (unit->navSelection.u32 != 0xffffffffu && g_nav.points[unit->navSelection.u32 & 0xff].state != 0) {
            int32_t bearing = Render_Ftol((double)g_compassTurn - ((double)yaw - (double)g_navAnswer.heading));

            W12C_Rotated(canvas, (const void *)shape, bearing * 10);
        }
        W12C_Release(g_hudShapeNames[0x2], FILE_EXT(FX_SHP));
    }
    self = PTRTAB(g_playerSelf);
    target = self->selection.u32 & 0xff;
    if (self->selection.u32 != 0xffffffffu && (self->selection.u32 & 0xf00) == 0x200 && PTRTAB(target) != 0 &&
        UNIT(target)->gearRec != 0 && (UNIT(target)->gearRec)->mode.u32 == 2) {
        const char *name = (Unit_SideOf((int)target) == 1 ? g_hudShapeNames[0x3] : g_hudShapeNames[0x52]);

        shape = ((uint8_t *)Cache_Load((char *)name, (char *)FILE_EXT(FX_SHP), (uint32_t *)(0)));
        W12C_Rotated(canvas, (const void *)shape, Render_Ftol((double)pitch * (double)g_compassStep));
        W12C_Release(name, FILE_EXT(FX_SHP));
    }
    font = ((uint8_t *)Cache_Load((char *)(g_hudFont.image), (char *)FILE_EXT(FX_FONT), (uint32_t *)(0)));
    if (font != 0) {
        uint32_t x = (HUD_PANEL(24))->at0b0.u32, y = (HUD_PANEL(24))->at0ac.u32;

        g_hudFont.style[0x12] = 0xc;
        Crt_SPrintf(text, (const char *)((uint8_t *)g_strFmtDB), Render_Ftol((double)heading));
        if (g_textMultiByte != 0)
            Gfx_DrawText16(canvas, (int32_t)y, (int32_t)x, font, (const uint8_t *)text, (const uint8_t *)g_hudFont.style);
        else
            Gfx_DrawText(canvas, (int32_t)y, (int32_t)x, font, (const uint8_t *)text, (const uint8_t *)g_hudFont.style);
        g_hudFont.style[0x12] = 9;
        W12C_Release(g_hudFont.image, FILE_EXT(FX_FONT));
    }
}