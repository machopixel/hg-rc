#include "hud_draw_10.h"
#include "../data/hudobject.h"
#include "../data/gearblock.h"
#include "../data/units.h"
#include "../gear/flashtext_start.h"
#include "ai_choose.h"
#include "../files/crt_f.h"
#include "../util/access.h"
#include "cache_load.h"
#include "gfx_draw.h"
#include "../data/netgame.h"
#include "../data/menu.h"
#include "../data/pool.h"
#include "../data/readout.h"
#include "../data/texts.h"
#include "../data/tables9.h"
#include "../data/game9.h"
#include "../data/state9.h"
#include "../data/screen9.h"
#include "../data/strings9.h"
#include "../data/records10.h"
#include "../crt/crt_f_4.h"
#include "../files/cache_load.h"
#include "../files/lang_key.h"
#include "../gfx/gfx_draw_5.h"
#include "../misc/flashtext_start.h"
static const char g_hudStrFmtSFmtI[8] = "%s%i";  /* %s%i (was 0x10151e68) */

#define SELF g_playerSelf

static void *W9b_Font(void)
{
    return Cache_Load((char *)(((void *)(uintptr_t)g_hudFont.image)), (char *)((void *)FILE_EXT(FX_FONT)), (uint32_t *)(0));
}

/* The text drawn at the pane's position with the routine of the display mode. */
static void W9b_Draw(HudPtr pane, void *font, const char *text)
{
    uint32_t y = (uint32_t)pane->anchor->y;
    uint32_t x = (uint32_t)pane->anchor->x;
    ScreenRect *target = pane->pane;

    if (g_textMultiByte != 0)
        Gfx_DrawText16((void *)(target), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
    else
        Gfx_DrawText((void *)(target), x, y, (const uint8_t *)(font), (const uint8_t *)(text), (const uint8_t *)(((void *)g_hudFont.style)));
}

static void W9b_ReleaseFont(void)
{
    Name_Release((const uint32_t *)g_hudFont.image, (const char *)FILE_EXT(FX_FONT));
}

// FUNCTION: HGSIM 0x100cf69a
void __cdecl Hud_DrawScore(HudPtr pane)
{
    void *font;
    char text[0x20];

    if (pane->shown.s16 == 0)
        return;
    font = W9b_Font();
    if (font == 0)
        return;
    if (g_netActive != 0 && g_respawnState == 0 && g_missionOver == 0 && g_panelSlide.state == 0) {
        Crt_SPrintf(text, (g_hudStrFmtSFmtI), g_text.kills, g_matchKills);
        W9b_Draw(pane, font, text);
    }
    W9b_ReleaseFont();
}

// FUNCTION: HGSIM 0x100cf7e3
void __cdecl Hud_DrawStatusText(HudPtr pane)
{
    GearPtr block;
    const char *text;
    void *font;

    if (pane->shown.s16 == 0)
        return;
    block = UNIT(SELF)->gearRec;
    switch (block->turretMode.u32) {
    case 1:
    case 2:
        text = g_text.autopilot;
        break;
    case 6:
        text = ((const char *)&g_hudTextAt);
        FlashText_Start(3);
        block->turretMode.u32 = 0;
        break;
    default:
        return;
    }
    font = W9b_Font();
    if (font == 0)
        return;
    g_hudFont.style[HUD_STYLE_COLOUR] = 0xf;
    if ((int8_t)text[0] != 0)
        W9b_Draw(pane, font, text);
    g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    W9b_ReleaseFont();
}
