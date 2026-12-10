#include "title_show.h"
#include "../data/panelslot.h"
#include "../ai/clock_aux.h"
#include "../util/access.h"
#include "../hud/cache_load.h"
#include "../hud/gfx_draw.h"
#include "../data/pool.h"
#include "../data/tables9.h"
#include "../data/screen9.h"
#include "../data/records9.h"
#include "../core/clock_aux.h"
#include "../files/cache_load.h"
#include "../gfx/gfx_draw_5.h"
#include "../render/gfx_draw.h"

typedef uint32_t(__cdecl *W9c7ResourceFn)(const char *name, const char *ext, void *out);
typedef int(__cdecl *W9c7ShapeFn)(uint32_t pane, uint32_t shape, int32_t a, int32_t x, int32_t y);
typedef int(__cdecl *W9c7TextFn)(uint32_t pane, int32_t x, int32_t y, uint32_t font, const char *text, void *pal);


// FUNCTION: HGSIM 0x1007e0ff
void __cdecl Title_Show(void)
{
    int i;

    for (i = 0; i < 2; i++) {
        PanelSlot *m = PSLOT(i);
        uint8_t *font, *shape;
        ScreenRect *pane;
        const char *text;
        uint32_t x, y;

        if (m->inUse == 0)
            continue;
        if (Clock_GameElapsed() >= m->expiry) {
            m->inUse = 0;
            continue;
        }
        font = ((uint8_t *)Cache_Load(m->font, (char *)((const char *)FILE_EXT(FX_FONT)), (uint32_t *)(0)));
        if (font == 0)
            continue;
        shape = ((uint8_t *)Cache_Load(m->shape, (char *)((const char *)FILE_EXT(FX_SHP)), (uint32_t *)(0)));
        if (shape == 0)
            continue;
        g_hudFont.style[HUD_STYLE_COLOUR] = 0xfe;
        W30_Shape(m->pane, shape, 0, 0, 0);
        text = m->text;
        y = (uint32_t)m->pos.y;
        x = (uint32_t)m->pos.x;
        pane = m->pane;
        if (g_textMultiByte != 0)
            Gfx_DrawText16(pane, (int32_t)x, (int32_t)y, font, (const uint8_t *)text, (const uint8_t *)(((uint8_t *)g_hudFont.style)));
        else
            Gfx_DrawText(pane, (int32_t)x, (int32_t)y, font, (const uint8_t *)text, (const uint8_t *)(((uint8_t *)g_hudFont.style)));
        g_hudFont.style[HUD_STYLE_COLOUR] = 9;
    }
}
